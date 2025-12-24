#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "task.h"

// Status tugas menggunakan bit
#define BELUM_SELESAI 0x0
#define SELESAI       0x1

// Mengecek apakah nama hanya berisi huruf dan spasi
int validNama(const char *nama) {
    for (int i = 0; nama[i]; i++) {
        if (!isalpha(nama[i]) && nama[i] != ' ' && nama[i] != '\n') {
            return 0;
        }
    }
    return 1;
}

// Menambahkan tugas baru 
Tugas* tambahTugas(Tugas *head) {
    Tugas *baru = (Tugas*) malloc(sizeof(Tugas));
    baru->namaTugas = (char*) malloc(100 * sizeof(char));
    baru->kategori  = (char*) malloc(50 * sizeof(char));

    // input nama tugas
    while (1) {
        printf("Masukkan nama tugas: ");
        getchar();
        fgets(baru->namaTugas, 100, stdin);
        strtok(baru->namaTugas, "\n");

        if (validNama(baru->namaTugas)) break;
        printf("Nama tugas tidak valid.\n");
    }

    // input kategori tugas 
    while (1) {
        printf("Masukkan kategori tugas: ");
        fgets(baru->kategori, 50, stdin);
        strtok(baru->kategori, "\n");

        if (validNama(baru->kategori)) break;
        printf("Kategori tidak valid. Hanya huruf dan spasi.\n");
    }

    // input minggu deadline
    while (1) {
        printf("Masukkan minggu deadline (1-16): ");
        if (scanf("%d", &baru->mingguDeadline) != 1) {
            printf("Input tidak valid.\n");
            while (getchar() != '\n');
            continue;
        }
        if (baru->mingguDeadline >= 1 && baru->mingguDeadline <= 16) break;
        printf("Minggu harus antara 1 sampai 16.\n");
    }

    baru->status = BELUM_SELESAI;
    baru->next = NULL;

    if (!head) return baru;

    Tugas *curr = head;
    while (curr->next) {
        curr = curr->next;
    }
    curr->next = baru;

    return head;
}


// Menampilkan semua tugas
void tampilkanSemuaTugas(Tugas *head) {
    int i = 1;

    if (!head) {
        printf("Belum ada tugas.\n");
        return;
    }

    while (head) {
        printf("%d. %s | Kategori: %s | Minggu %d | %s\n",
            i++,
            head->namaTugas,
            head->kategori,
            head->mingguDeadline,
            (head->status & SELESAI) ? "SELESAI" : "AKTIF");
        head = head->next;
    }
}

// Menampilkan tugas yang belum selesai
void tampilkanTugasAktif(Tugas *head) {
    int i = 1;
    int ada = 0;

    while (head) {
        if (!(head->status & SELESAI)) {
            printf("%d. %s | Kategori: %s | Minggu %d\n",
                i++, head->namaTugas, head->kategori, head->mingguDeadline);
            ada = 1;
        }
        head = head->next;
    }

    if (!ada) {
        printf("Tidak ada tugas aktif.\n");
    }
}

// Menandai tugas menjadi selesai 
void tandaiTugasSelesai(Tugas *head) {
    int pilih, i = 1;

    if (!head) {
        printf("Belum ada tugas.\n");
        return;
    }

    tampilkanSemuaTugas(head);

    while (1) {
        printf("Pilih nomor tugas yang selesai: ");
        if (scanf("%d", &pilih) != 1) {
            printf("Input tidak valid.\n");
            while (getchar() != '\n');
            continue;
        }
        if (pilih < 1) {
            printf("Nomor tidak valid.\n");
            continue;
        }
        break;
    }

    Tugas *curr = head;
    while (curr && i < pilih) {
        curr = curr->next;
        i++;
    }

    if (curr) {
        curr->status |= SELESAI;
        printf("Tugas ditandai selesai.\n");
    } else {
        printf("Nomor tugas tidak ditemukan.\n");
    }
}

// Menampilkan statistik tugas 
void hitungStatistik(Tugas *head) {
    Statistik stat = {0, 0, 0};

    while (head) {
        stat.total++;
        if (head->status & SELESAI)
            stat.selesai++;
        else
            stat.aktif++;
        head = head->next;
    }

    printf("\nStatistik Tugas\n");
    printf("Total   : %d\n", stat.total);
    printf("Aktif   : %d\n", stat.aktif);
    printf("Selesai : %d\n", stat.selesai);
}

// Membersihkan memori 
void bebasMemori(Tugas *head) {
    while (head) {
        Tugas *tmp = head;
        head = head->next;
        free(tmp->namaTugas);
        free(tmp->kategori);
        free(tmp);
    }
}