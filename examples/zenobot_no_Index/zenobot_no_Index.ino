#include <zenobot.h>
zenobot ichibot;

/* 
Lakukan kalibrasi sensor terlebih dahulu.

Program ini akan menjalankan robot dengan kecepatan 120 selama 10 detik atau 10000 mS.
jalankan robot dilintasan melingkar atau kotak.
program ini hanya untuk melakukan test bahwa robot dapat berjalan normal mengikuti garis.

Untuk melakukan path planning gunakan example WITH INDEX.
*/

void setup() {
  /* Init Robot */
  ichibot.begin();

  /* Set PID (Kp, Ki, Kd) */
  ichibot.setPID(18, 0.4 , 0.5);

  /* Logika untuk mengatur polaritas motor jika arah terbalik
  Cari kombinasi yang tepat agar logika arah putaran motor dc sesuai. pilih salah satu dibawah ini:
  ichibot.polaritasMotor(0, 0);
  ichibot.polaritasMotor(1, 0);
  ichibot.polaritasMotor(0, 1);
  ichibot.polaritasMotor(1, 1);
  */
  ichibot.polaritasMotor(1, 0);

  /* Mengatur logika belok robot atau index */
  ichibot.setIndex(0, LURUS,  0, S_SEMUA, 120, 10000);

  /* Mengatur nomor index untuk robot berhenti */
  ichibot.stopIndex(0);
}

void loop() {
  /* Program utama menjalankan robot, tidak perlu dirubah */
  ichibot.RobotLoop();
}


