/*******************************************************

********************************************************/

#ifndef zenobot_h
#define zenobot_h

#include <Arduino.h>

#include <SPI.h>
#include <Wire.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_GFX.h>
#include <EEPROM.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define SCREEN_ADDRESS 0x3C

#define OLED_RESET -1 // Reset pin # (or -1 if sharing Arduino reset pin)
Adafruit_SSD1306 lcd(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

#define pin_sensor A0
#define pin_A_mux 2
#define pin_B_mux 3
#define pin_C_mux 4

#define pin_dir_motor_L 6  // 5     //6
#define pin_pwm_motor_L 9  // 6    //9
#define pin_dir_motor_R 5  // 9     //5
#define pin_pwm_motor_R 10 // 10     //10

#define pin_button_OK 12
#define pin_button_UPL 11
#define pin_button_DOWNL 8
#define pin_button_UPR A3
#define pin_button_DOWNR A2

#define pin_buzzer 7

#define button_OK digitalRead(pin_button_OK)
#define button_UPL digitalRead(pin_button_UPL)
#define button_DOWNL digitalRead(pin_button_DOWNL)
#define button_UPR digitalRead(pin_button_UPR)
#define button_DOWNR digitalRead(pin_button_DOWNR)

#define max_index 50

boolean A[8] = {0, 0, 1, 1, 0, 1, 0, 1};
boolean B[8] = {0, 1, 1, 0, 1, 0, 0, 1};
boolean C[8] = {1, 1, 1, 1, 0, 0, 0, 0};

char buff[100];
int Sensor = 0;
int index_menu = 0;
int run_speed;
byte stop_Index = 0;
byte Kp = 0;
byte Ki = 0;
byte Kd = 0;
boolean polMotor_L = 0;
boolean polMotor_R = 0;

/* DATA INDEX DAN PATH PLANNING*/
#define KIRI -30, 150
#define KANAN 150, -30
#define LURUS 100, 100
#define STOP 0, 0
#define PUTAR_KANAN 70, -120
#define PUTAR_KIRI -120, 70


#define GARIS_HITAM 0
#define GARIS_PUTIH 1

#define OR 1
#define XOR 2

#define S_KIRI_TENGAH 0b00011000, 0b10000000, XOR
#define S_KANAN_TENGAH 0b00011000, 0b00000001, XOR
#define S_KANAN 0b00000001, 0b00000000, OR
#define S_KIRI 0b10000000, 0b00000000, OR
#define S_KIRI_KANAN 0b10000000, 0b00000001, XOR
#define S_SEMUA 0b11111111, 0b11111111, OR

struct dataIndex
{
  byte sensorBitValue[2];
  byte modeSensor;
  int L;
  int R;
  int D;
  byte SA;
  long TA;
};

struct dataSetting
{
  int speed;
  byte stopIndex;
  unsigned int calibration_value[8];
  char name[15];
};

dataSetting setting;
dataIndex DataIndex;

class zenobot
{
private:
public:
  void saveSetting()
  {
    EEPROM.put(0, setting);
  }

  void loadSetting()
  {
    EEPROM.get(0, setting);
  }

  void savePlan(byte index)
  {
    EEPROM.put(sizeof(setting) + (index * sizeof(DataIndex)), DataIndex);
  }

  void loadPlan(byte index)
  {
    DataIndex = EEPROM.get(sizeof(setting) + (index * sizeof(DataIndex)), DataIndex);
  }

  void polaritasMotor(boolean left, boolean right)
  {
    polMotor_L = left;
    polMotor_R = right;
  }

  void setPID(byte p, float i, byte d)
  {
    Kp = p;
    Ki = i;
    Kd = d;
  }

  byte readSensor()
  {
    unsigned int valSensor[8];
    byte dataSensorBit = 0b00000000;
    for (int i = 0; i < 8; i++)
    {
      digitalWrite(pin_A_mux, A[i]);
      digitalWrite(pin_B_mux, B[i]);
      digitalWrite(pin_C_mux, C[i]);
      delayMicroseconds(20);
      valSensor[i] = analogRead(pin_sensor);
      if (valSensor[i] > setting.calibration_value[i])
      {
        dataSensorBit = dataSensorBit + (0b10000000 >> i);
      }
    }
    return dataSensorBit;
  }

  void setMotor(int LL, int RR)
  {
    if (polMotor_R == 0)
    {
      if (RR > 0)
      {
        digitalWrite(pin_dir_motor_R, LOW);
      }
      else
      {
        digitalWrite(pin_dir_motor_R, HIGH);
        RR = 255 + RR;
      }
      analogWrite(pin_pwm_motor_R, RR);
    }
    else
    {
      if (RR > 0)
      {
        digitalWrite(pin_pwm_motor_R, LOW);
      }
      else
      {
        digitalWrite(pin_pwm_motor_R, HIGH);
        RR = 255 + RR;
      }
      analogWrite(pin_dir_motor_R, RR);
    }

    if (polMotor_L == 0)
    {
      if (LL > 0)
      {
        digitalWrite(pin_dir_motor_L, LOW);
      }
      else
      {
        digitalWrite(pin_dir_motor_L, HIGH);
        LL = 255 + LL;
      }
      analogWrite(pin_pwm_motor_L, LL);
    }
    else
    {
      if (LL > 0)
      {
        digitalWrite(pin_pwm_motor_L, LOW);
      }
      else
      {
        digitalWrite(pin_pwm_motor_L, HIGH);
        LL = 255 + LL;
      }
      analogWrite(pin_dir_motor_L, LL);
    }
  }

  double P = 0;
  double D = 0;
  double I = 0;
  double error = 0;
  double lastError = 0;
  double lastProcess = 0;
  double sumOut = 0;

  void followLine(byte dataSensor)
  {
    double current_millis = millis();
    double deltaTime = (current_millis - lastProcess) / 1000;
    switch (dataSensor)
    {
    case 0b00011000:
      error = 0;
      break;
    case 0b00011100:
      error = -1;
      break;
    case 0b00111000:
      error = 1;
      break;
    case 0b00001000:
      error = -1;
      break;
    case 0b00010000:
      error = 1;
      break;
    case 0b00001100:
      error = -2;
      break;
    case 0b00110000:
      error = 2;
      break;
    case 0b00001110:
      error = -3;
      break;
    case 0b01110000:
      error = 3;
      break;
    case 0b00000100:
      error = -3;
      break;
    case 0b00100000:
      error = 3;
      break;
    case 0b00000110:
      error = -4;
      break;
    case 0b01100000:
      error = 4;
      break;
    case 0b00000010:
      error = -5;
      break;
    case 0b01000000:
      error = 5;
      break;
    case 0b00000011:
      error = -6;
      break;
    case 0b11000000:
      error = 6;
      break;
    case 0b00000001:
      error = -8;
      break;
    case 0b10000000:
      error = 8;
      break;
    }

    P = error * Kp;
    D = ((error - lastError) * Kd) / deltaTime;
    if (dataSensor & 0b01111110){
      sumOut = 0;
      I = 0;
    } else {
      sumOut += error * deltaTime;
      I = sumOut * Ki;
    }

    double rateError = error - lastError;
    lastError = error;
    double moveVal = P + I + D;
    double moveLeft = run_speed - moveVal;
    double moveRight = run_speed + moveVal;

    if (moveLeft > 255)
    {
      moveLeft = 255;
    }
    if (moveLeft < -255)
    {
      moveLeft = -255;
    }
    if (moveRight > 255)
    {
      moveRight = 255;
    }
    if (moveRight < -255)
    {
      moveRight = -255;
    }
    setMotor(moveLeft, moveRight);
  }

  void setIndex(byte index, int L, int R, int D, unsigned int sensor0, unsigned int sensor1, byte modeSensor, byte SA, long TA)
  {
    DataIndex.sensorBitValue[0] = sensor0;
    DataIndex.sensorBitValue[1] = sensor1;
    DataIndex.L = L;
    DataIndex.R = R;
    DataIndex.D = D;
    DataIndex.SA = SA;
    DataIndex.TA = TA;
    DataIndex.modeSensor = modeSensor;
    savePlan(index);
  }

  void stopIndex(byte idx)
  {
    setting.stopIndex = idx;
    saveSetting();
  }

  void setLangkah(byte index, int L, int R, int D, unsigned int sensor0, unsigned int sensor1, byte modeSensor, byte SA, long TA)
  {
    setIndex(index, L, R, D, sensor0, sensor1, modeSensor, SA, TA);
  }

  void stopLangkah(byte idx)
  {
    stopIndex(idx);
  }

  void calibrate_sensor()
  {
    unsigned int minValue[8] = {1023, 1023, 1023, 1023, 1023, 1023, 1023, 1023};
    unsigned int maxValue[8] = {0, 0, 0, 0, 0, 0, 0, 0};

    digitalWrite(pin_buzzer, HIGH);
    delay(200);
    digitalWrite(pin_buzzer, LOW);
    delay(50);
    delay(300);

    unsigned long LMC = millis();
    setMotor(-50, 50);
    while (millis() - LMC < 5300)
    {
      for (int i = 0; i < 8; i++)
      {
        digitalWrite(pin_A_mux, A[i]);
        digitalWrite(pin_B_mux, B[i]);
        digitalWrite(pin_C_mux, C[i]);
        delayMicroseconds(20);
        if (analogRead(pin_sensor) > maxValue[i])
        {
          maxValue[i] = analogRead(pin_sensor);
        }
        if (analogRead(pin_sensor) < minValue[i])
        {
          minValue[i] = analogRead(pin_sensor);
        }
      }

      if (!button_OK)
      {
        delay(300);
        index_menu = 0;
        lcd.clearDisplay();
        lcd.setTextSize(1);
        setMotor(0, 0);
        break;
      }
    }
    setMotor(0, 0);
    lcd.clearDisplay();
    lcd.setTextSize(1);

    for (int a = 0; a < 3; a++)
    {
      digitalWrite(pin_buzzer, HIGH);
      delay(100);
      digitalWrite(pin_buzzer, LOW);
      delay(50);
    }

    for (int i = 0; i < 8; i++)
    {
      setting.calibration_value[i] = maxValue[i] - ((maxValue[i] - minValue[i]) / 2);
    }
    saveSetting();
  }

  void display_sensor()
  {
    int sens = readSensor();
    for (int i = 0; i < 8; i++)
    {
      if ((sens << i) & 0b10000000)
      {
        lcd.fillRect(22 + (11 * i), 12, 8, 13, WHITE);
      }
      else
      {
        lcd.fillRect(22 + (11 * i), 12, 8, 13, BLACK);
        lcd.fillRect(22 + (11 * i), 12 + 13 - 1, 8, 1, WHITE);
      }
    }
  }

  void run_robot()
  {
    while (1)
    {
    }
  }

  void begin()
  {
    Serial.begin(9600);
    if (!lcd.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS))
    { // Address 0x3D for 128x64
      Serial.println(F("SSD1306 allocation failed"));
      for (;;)
        ;
    }

    loadSetting();
    if (strcmp(setting.name, "zenobot") != 0)
    {
      strcpy(setting.name, "zenobot");
      setting.speed = 60;
      saveSetting();
    }

    lcd.clearDisplay();
    pinMode(pin_A_mux, OUTPUT);
    pinMode(pin_B_mux, OUTPUT);
    pinMode(pin_C_mux, OUTPUT);
    pinMode(pin_sensor, INPUT);
    pinMode(pin_buzzer, OUTPUT);
    pinMode(pin_button_OK, INPUT_PULLUP);
    pinMode(pin_button_UPL, INPUT_PULLUP);
    pinMode(pin_button_DOWNL, INPUT_PULLUP);
    pinMode(pin_button_UPR, INPUT_PULLUP);
    pinMode(pin_button_DOWNR, INPUT_PULLUP);

    loadSetting();
    digitalWrite(pin_buzzer, HIGH);
    delay(100);
    digitalWrite(pin_buzzer, LOW);
    delay(60);
    digitalWrite(pin_buzzer, HIGH);
    delay(100);
    digitalWrite(pin_buzzer, LOW);

    lcd.setTextColor(WHITE);
    lcd.clearDisplay();
    lcd.display();

    setMotor(0, 0);

    for (int a = 0; a < max_index; a++)
    {
      setIndex(a, 0, 0, 0, 0b00000000, 0b00000000, 5, 0, 0);
    }

    lcd.setCursor(34, 15);
    lcd.print(F("HELLO WORLD"));
    lcd.setCursor(0, 30);
    lcd.print(F("ZENO BOT LINE FOLLOWER"));
    lcd.setCursor(25, 45);
    lcd.print(F("WWW.zalswaw.ID"));
    lcd.display();

    delay(1000);
    lcd.clearDisplay();

    // Serial.println(sizeof(DataIndex));
  }

  void RobotLoop()
  {
    lcd.setCursor(0, 0);
    lcd.print(F("ZENO BOT LINE FOLLOWER"));
    display_sensor();
    switch (index_menu)
    {
    case 0:
      lcd.setTextSize(1);
      lcd.setCursor(0, 30);
      lcd.print(F("> RUN"));
      lcd.setCursor(0, 40);
      sprintf(buff, "  SPEED:%3d", setting.speed);
      lcd.print(buff);
      lcd.setCursor(0, 50);
      lcd.print(F("  CALIBRATE SENSOR"));
      break;
    case 1:
      lcd.setTextSize(1);
      lcd.setCursor(0, 30);
      lcd.print(F("  RUN"));
      lcd.setCursor(0, 40);
      sprintf(buff, "> SPEED:%3d", setting.speed);
      lcd.print(buff);
      lcd.setCursor(0, 50);
      lcd.print(F("  CALIBRATE SENSOR"));
      break;
    case 2:
      lcd.setTextSize(1);
      lcd.setCursor(0, 30);
      lcd.print(F("  RUN"));
      lcd.setCursor(0, 40);
      sprintf(buff, "  SPEED:%3d", setting.speed);
      lcd.print(buff);
      lcd.setCursor(0, 50);
      lcd.print(F("> CALIBRATE SENSOR"));
      break;
    }

    if (!button_UPL)
    {
      index_menu--;
      delay(90);
    }
    else if (!button_DOWNL)
    {
      index_menu++;
      delay(90);
    }

    if (index_menu > 2)
      index_menu = 2;
    if (index_menu < 0)
      index_menu = 0;

    /* RUN ROBOT */
    if (index_menu == 0)
    {
      if (!button_OK)
      {
        lcd.clearDisplay();
        delay(300);
        run_speed = setting.speed;
        lcd.setCursor(25, 30);
        lcd.setTextSize(2);
        lcd.print(F("RUNNING"));
        lcd.display();
        byte IndexNow = 0;

        long timer = 0;
        byte sensor;
        loadPlan(IndexNow);
        loadSetting();
        byte do_action = 0;
        while (1)
        {
          sensor = readSensor();
          if (DataIndex.modeSensor == XOR)
          {
            if (sensor & DataIndex.sensorBitValue[0])
            {
              if (sensor & DataIndex.sensorBitValue[1])
              {
                do_action = 1;
              }
            }
          }
          else if (DataIndex.modeSensor == OR)
          {
            if (sensor & DataIndex.sensorBitValue[0])
            {
              do_action = 2;
            }
          }

          if ((do_action > 0) || (IndexNow == 0))
          {
            digitalWrite(pin_buzzer, HIGH);
            setMotor(DataIndex.L, DataIndex.R);
            delay(DataIndex.D);

            if (IndexNow != setting.stopIndex){
              while(1){
                if (sensor & 0b01111110){
                  break;
                }
              }
            }

            digitalWrite(pin_buzzer, LOW);

            timer = DataIndex.TA;
            run_speed = DataIndex.SA;

            unsigned long lastmsg = millis();
            while ((millis() - lastmsg) < timer)
            {
              sensor = readSensor();
              followLine(sensor);
              if (!button_OK)
              {
                delay(300);
                break;
              }
            }

            timer = 0;
            if (IndexNow == setting.stopIndex)
            {
              setMotor(0, 0);
              lcd.clearDisplay();
              lcd.setCursor(25, 30);
              lcd.setTextSize(2);
              lcd.print(F("FINISH"));
              lcd.display();
              digitalWrite(pin_buzzer, HIGH);
              delay(100);
              digitalWrite(pin_buzzer, LOW);
              delay(60);
              digitalWrite(pin_buzzer, HIGH);
              delay(100);
              digitalWrite(pin_buzzer, LOW);
              delay(60);
              digitalWrite(pin_buzzer, HIGH);
              delay(100);
              digitalWrite(pin_buzzer, LOW);
              delay(1000);
              break;
            }

            IndexNow++;
            loadPlan(IndexNow);
            run_speed = setting.speed;
            do_action = 0;
          }

          followLine(sensor);
          if (!button_OK)
          {
            delay(300);
            index_menu = 0;
            lcd.clearDisplay();
            lcd.setTextSize(1);
            setMotor(0, 0);
            break;
          }
        }
      }
    }

    /* SET SPEED */
    if (index_menu == 1)
    {
      // if (!button_OK)  index_menu = 0;

      if (!button_UPR)
      {
        setting.speed += 5;
        if (setting.speed > 255)
          setting.speed = 255;
        delay(50);
        saveSetting();
      }
      else if (!button_DOWNR)
      {
        setting.speed -= 5;
        if (setting.speed < 0)
          setting.speed = 0;
        delay(50);
        saveSetting();
      }
    }

    /* CALIBRATE SENSOR */
    if (index_menu == 2)
    {
      if (!button_OK)
      {
        lcd.clearDisplay();
        delay(300);
        lcd.setCursor(11, 10);
        lcd.setTextSize(2);
        lcd.print(F("CALIBRATE"));
        lcd.setCursor(48, 30);
        lcd.setTextSize(1);
        lcd.print(F("SENSOR"));
        lcd.display();
        calibrate_sensor();
        index_menu = 0;
      }
    }

    lcd.display();
    lcd.clearDisplay();
  }
};
#endif
