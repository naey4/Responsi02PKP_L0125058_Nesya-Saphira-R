#include <stdio.h>
#include "analysis.h"

// Analisis collision deadline
void analisisDeadline(Tugas *head, int mingguSekarang) {
    int jumlah = 0;

    while (head != NULL) {
        if (head->status == BELUM_SELESAI && head->mingguDeadline == mingguSekarang) {
            jumlah++;
        }
        head = head->next;
    }

    CollisionLevel level =
        jumlah >= 3 ? DANGER :
        jumlah == 2 ? WARNING : SAFE;

    printf("\nCollision Minggu %d: ", mingguSekarang);
    if (level == SAFE) printf("SAFE\n");
    else if (level == WARNING) printf("WARNING\n");
    else printf("DANGER\n");
}