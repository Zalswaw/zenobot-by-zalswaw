#include <zenobot.h>
zenobot ichibot;

/* 
Lakukan kalibrasi sensor terlebih dahulu.

Program ini akan menjalankan robot sesuai dengan index yang sudah ditentukan.
contoh track untuk latihan bisa di download di www.ichibot.id
*/

void setup() {
  /* Init Robot */
  ichibot.begin();

  /* Set PID (Kp, Ki, Kd) */
  ichibot.setPID(17, 0.4, 0.3);

  /* Logika untuk mengatur polaritas motor jika arah terbalik
  Cari kombinasi yang tepat agar logika arah putaran motor dc sesuai. pilih salah satu dibawah ini:
  ichibot.polaritasMotor(0, 0);
  ichibot.polaritasMotor(1, 0);
  ichibot.polaritasMotor(0, 1);
  ichibot.polaritasMotor(1, 1);
  */
  ichibot.polaritasMotor(1, 0);

  /* Mengatur logika belok robot atau index */
  ichibot.setIndex(0, LURUS, 100, S_SEMUA, 120, 300);
  ichibot.setIndex(1, KANAN, 200, S_KANAN, 120, 150);
  ichibot.setIndex(2, KANAN, 200, S_KANAN, 120, 350);
  ichibot.setIndex(3, KIRI, 200, S_KIRI, 120, 900);
  ichibot.setIndex(4, KANAN, 200, S_KANAN, 120, 100);
  ichibot.setIndex(5, KANAN, 200, S_KANAN, 120, 900);
  ichibot.setIndex(6, LURUS, 200, S_KIRI_KANAN, 0, 0);

  /* Mengatur nomor index untuk robot berhenti */
  ichibot.stopIndex(6);
}

void loop() {
  /* Program utama menjalankan robot, tidak perlu dirubah */
  ichibot.RobotLoop();
}


