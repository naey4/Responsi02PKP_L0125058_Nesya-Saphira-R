#ifndef ANALYSIS_H
#define ANALYSIS_H

#include "task.h"

typedef enum {
    SAFE,
    WARNING,
    DANGER
} CollisionLevel;

void analisisDeadline(Tugas *head, int mingguSekarang);

#endif