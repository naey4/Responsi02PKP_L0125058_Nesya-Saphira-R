#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "file.h"

// Simpan data ke file
void simpanKeFile(Tugas *head) {
    FILE *fp = fopen("tasks.txt", "w");

    while (head != NULL) {
        fprintf(fp, "%s|%d|%d\n",
                head->namaTugas,
                head->mingguDeadline,
                head->status);
        head = head->next;
    }
    fclose(fp);
}

// Muat data dari file
Tugas* muatDariFile() {
    FILE *fp = fopen("tasks.txt", "r");
    if (!fp) return NULL;

    Tugas *head = NULL, *tail = NULL;
    char baris[200];

    while (fgets(baris, sizeof(baris), fp)) {
        Tugas *baru = malloc(sizeof(Tugas));
        baru->namaTugas = malloc(100);

        sscanf(baris, "%[^|]|%d|%d",
               baru->namaTugas,
               &baru->mingguDeadline,
               (int*)&baru->status);

        baru->next = NULL;

        if (!head) head = tail = baru;
        else {
            tail->next = baru;
            tail = baru;
        }
    }
    fclose(fp);
    return head;
}