#include "training.h"

#include <stdio.h>
#include <stddef.h>

typedef struct SetTemplate {
    float oneRepMaxRatio;
    int reps;
    bool amrap;
} SetTemplate;

typedef SetTemplate DayTemplate[3];

static DayTemplate weekTemplate[] = {
    { {0.65, 5, false}, {0.75, 5, false}, {0.85, 5, true} },
    { {0.70, 3, false}, {0.80, 3, false}, {0.90, 3, true} },
    { {0.75, 5, false}, {0.85, 3, false}, {0.95, 1, true} },
    { {0.40, 5, false}, {0.50, 5, false}, {0.60, 5, false} }
};
int weekTemplateSize = sizeof(weekTemplate) / sizeof(weekTemplate[0]);

static int current_sets = 0;
static TrainingSet training_sets[10];

int round_nearest(float num) {
    return (int)(num + (num >= 0 ? 0.5f : -0.5f));
}

void set_training_set_str_rep(TrainingSet *set) {
    int weight_rounded = round_nearest(set->weight / 1000.0);
    snprintf(set->str_repr, sizeof(set->str_repr), "%dkg x %d%s reps", weight_rounded, set->reps, set->amrap ? "+" : "");
}

void init_training_day(int week, int oneRepMax) {
    for (int set = 0; set != 3; ++set) {
        SetTemplate *template = &weekTemplate[week][set];
        training_sets[set].weight = oneRepMax * template->oneRepMaxRatio;
        training_sets[set].amrap = template->amrap;
        training_sets[set].reps = template->reps;
        set_training_set_str_rep(&training_sets[set]);
    }
    current_sets = 3;
};

TrainingSet *get_training_set(int set) {
    if (current_sets < set) return NULL;
    return &training_sets[set];
}
