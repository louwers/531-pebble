#include <stdbool.h>

typedef struct TrainingSet {
    float weight;
    int reps;
    bool amrap;
    char str_repr[20];
} TrainingSet;

void init_training_day(int week, int oneRepMax);

TrainingSet *get_training_set(int set);
