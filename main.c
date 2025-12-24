#include <stdio.h>
#include "task.h"
#include "file.h"
#include "analysis.h"

int main() {
    Tugas *daftarTugas = muatDariFile();
    int pilihan, minggu;

    do {
        printf("\n===== DeadlineX =====\n");
        printf("1. Tambah Tugas\n");
        printf("2. Lihat Semua Tugas\n");
        printf("3. Lihat Tugas Aktif\n");
        printf("4. Tandai Tugas Selesai\n");
        printf("5. Analisis Deadline\n");
        printf("6. Statistik Tugas\n");
        printf("7. Keluar\n");

        // Validasi input menu
        printf("Pilih (1-7): ");
        if (scanf("%d", &pilihan) != 1) {
            printf("Input invalid! Masukkan angka (1-7).\n");
            while (getchar() != '\n'); // buang input salah
            continue;  // kembali ke menu
        }

        if (pilihan < 1 || pilihan > 7) {
            printf("Masukkan inputan yang sesuai (1-7)!\n");
            continue;
        }

        switch (pilihan) {
            case 1:
                daftarTugas = tambahTugas(daftarTugas);
                simpanKeFile(daftarTugas);
                break;
            case 2:
                tampilkanSemuaTugas(daftarTugas);
                break;
            case 3:
                tampilkanTugasAktif(daftarTugas);
                break;
            case 4:
                tandaiTugasSelesai(daftarTugas);
                simpanKeFile(daftarTugas);
                break;
            case 5:
                // Validasi input minggu (1-16)
                while (1) {
                    printf("Masukkan minggu sekarang (1-16): ");
                    if (scanf("%d", &minggu) != 1) {
                        printf("Input invalid! Masukkan angka (1-16).\n");
                        while (getchar() != '\n'); // buang input salah
                        continue;
                    }
                    if (minggu >= 1 && minggu <= 16) break;
                    printf("Input invalid! Masukkan minggu antara 1-16.\n");
                }
                analisisDeadline(daftarTugas, minggu);
                break;
            case 6:
                hitungStatistik(daftarTugas);
                break;
        }
    } while (pilihan != 7);

    bebasMemori(daftarTugas);
    return 0;
}