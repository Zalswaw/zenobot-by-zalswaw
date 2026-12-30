#include <zenobot.h>
zenobot zeno;

void setup() {

  zeno.begin();

  // Pengaturan PID
  zeno.setPID(17, 0.4, 0.3);

  // Pengaturan polaritas motor
  zeno.polaritasMotor(1, 0);

  // Urutan langkah robot
  zeno.setLangkah(1, LURUS, 100, S_SEMUA, 120, 300);
  zeno.setLangkah(2, KANAN, 200, S_KANAN, 120, 150);
  zeno.setLangkah(3, KANAN, 200, S_KANAN, 120, 350);
  zeno.setLangkah(4, KIRI, 200, S_KIRI, 120, 900);
  zeno.setLangkah(5, KANAN, 200, S_KANAN, 120, 100);
  zeno.setLangkah(6, KANAN, 200, S_KANAN, 120, 900);
  zeno.setLangkah(7, LURUS, 200, S_KIRI_KANAN, 0, 0);

  // Berhenti pada langkah ke-7
  zeno.stopLangkah(7);
}

void loop() {
  zeno.RobotLoop();
}