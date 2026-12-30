#include <zenobot.h>
zenobot zeno;

/* 
Petunjuk Penggunaan Program
1. Sebelum menjalankan program, lakukan kalibrasi sensor terlebih dahulu.
2. Program ini digunakan untuk menguji apakah robot dapat berjalan mengikuti garis dengan baik.
3. Robot akan berjalan 
4. Uji coba robot pada lintasan berbentuk lingkaran atau kotak.
5. Pastikan robot dapat mengikuti garis tanpa keluar dari lintasan
*/

void setup() {
  /* Init Robot */
  zeno.begin();

  /* Set PID (Kp, Ki, Kd) */
  zeno.setPID(18, 0.4 , 0.5);

  /* Logika untuk mengatur polaritas motor jika arah terbalik
  Cari kombinasi yang tepat agar logika arah putaran motor dc sesuai. pilih salah satu dibawah ini:
  zeno.polaritasMotor(0, 0);
  zeno.polaritasMotor(1, 0);
  zeno.polaritasMotor(0, 1);
  zeno.polaritasMotor(1, 1);
  */
  zeno.polaritasMotor(1, 0);

  /* Mengatur logika belok robot atau index */
  zeno.setIndex(0, LURUS,  0, S_SEMUA, 120, 10000);

  /* Mengatur nomor index untuk robot berhenti */
  zeno.stopIndex(0);
}

void loop() {
  /* Program utama menjalankan robot, tidak perlu dirubah */
  zeno.RobotLoop();
}


