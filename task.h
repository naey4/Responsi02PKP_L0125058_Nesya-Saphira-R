#ifndef TASK_H
#define TASK_H

// Enum status tugas
typedef enum {
    BELUM_SELESAI,
    SELESAI
} StatusTugas;

// Struct tugas (Linked List)
typedef struct Tugas {
    char *namaTugas;
    char *kategori;           
    int mingguDeadline;
    StatusTugas status;
    struct Tugas *next;
} Tugas;

typedef struct {
    int total;
    int aktif;
    int selesai;
} Statistik;

// Fungsi manajemen tugas
Tugas* tambahTugas(Tugas *head);
void tampilkanSemuaTugas(Tugas *head);
void tampilkanTugasAktif(Tugas *head);
void tandaiTugasSelesai(Tugas *head);
void hitungStatistik(Tugas *head);
void bebasMemori(Tugas *head);

#endif