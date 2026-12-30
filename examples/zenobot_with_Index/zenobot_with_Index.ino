#include <zenobot.h>
zenobot zeno;

/* 
Lakukan kalibrasi sensor terlebih dahulu.

Program ini akan menjalankan robot sesuai dengan index yang sudah ditentukan.
contoh track untuk latihan bisa di download di www.ichibot.id
*/

void setup() {
  /* Init Robot */
  zeno.begin();

  /* Set PID (Kp, Ki, Kd) */
  zeno.setPID(17, 0.4, 0.3);

  /* Logika untuk mengatur polaritas motor jika arah terbalik
  Cari kombinasi yang tepat agar logika arah putaran motor dc sesuai. pilih salah satu dibawah ini:
  zeno.polaritasMotor(0, 0);
  zeno.polaritasMotor(1, 0);
  zeno.polaritasMotor(0, 1);
  zeno.polaritasMotor(1, 1);
  */
  zeno.polaritasMotor(1, 0);

  /* Mengatur logika belok robot atau index */
  zeno.setIndex(0, LURUS, 100, S_SEMUA, 120, 300);
  zeno.setIndex(1, KANAN, 200, S_KANAN, 120, 150);
  zeno.setIndex(2, KANAN, 200, S_KANAN, 120, 350);
  zeno.setIndex(3, KIRI, 200, S_KIRI, 120, 900);
  zeno.setIndex(4, KANAN, 200, S_KANAN, 120, 100);
  zeno.setIndex(5, KANAN, 200, S_KANAN, 120, 900);
  zeno.setIndex(6, LURUS, 200, S_KIRI_KANAN, 0, 0);

  /* Mengatur nomor index untuk robot berhenti */
  zeno.stopIndex(6);
}

void loop() {
  /* Program utama menjalankan robot, tidak perlu dirubah */
  zeno.RobotLoop();
}


