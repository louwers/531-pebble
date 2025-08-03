#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Template for one day's session (main working set):
// oneRepMaxRatio: percentage of one-rep max, reps: number of reps, amrap: is it an AMRAP set?
typedef struct DayTemplate {
    double oneRepMaxRatio;
    int reps;
    bool amrep;
} DayTemplate;

// A week template is just three DayTemplates (e.g., three different lifts):
typedef DayTemplate WeekTemplate[3];

// Define the 4-week 5/3/1 cycle:
static WeekTemplate optionOne[] = {
    // Week 1: 65×5 squat, 75×5 bench, 85×5+ deadlift
    { {0.65, 5, false}, {0.75, 5, false}, {0.85, 5, true} },
    // Week 2: 70×3 squat, 80×3 bench, 90×3+ deadlift
    { {0.70, 3, false}, {0.80, 3, false}, {0.90, 3, true} },
    // Week 3: 75×5 squat, 85×3 bench, 95×1+ deadlift
    { {0.75, 5, false}, {0.85, 3, false}, {0.95, 1, true} },
    // Week 4 (Deload): 40×5 squat, 50×5 bench, 60×5 deadlift
    { {0.40, 5, false}, {0.50, 5, false}, {0.60, 5, false} }
};

// One element in the generated programme:
typedef struct {
    double weight;
    int reps;
    bool amrap;
} ProgrammeElement;

// Flexible array struct for a day's programme (length will be 1):
typedef struct {
    int length;
    ProgrammeElement elements[];
} Programme;

/**
 * Generate the programme for a specific week and day.
 * @param week      Week index (0-based, 0..3)
 * @param day       Day index within the week (0-based, 0..2)
 * @param oneRepMax User's one-rep max weight
 * @return          Pointer to a heap-allocated Programme with length=1, or NULL on error.
 *                  Call free() when done.
 */
Programme *get_programme(int week, int day, double oneRepMax) {
    int totalWeeks    = sizeof(optionOne) / sizeof(optionOne[0]);
    int daysPerWeek   = sizeof(optionOne[0]) / sizeof(optionOne[0][0]);

    if (week < 0 || week >= totalWeeks || day < 0 || day >= daysPerWeek) {
        return NULL; // invalid index
    }

    // Fetch the template for this week and day
    DayTemplate tpl = optionOne[week][day];

    // Allocate a programme struct for exactly one element
    Programme *prog = malloc(sizeof(Programme) + sizeof(ProgrammeElement));
    if (!prog) return NULL;

    prog->length = 1;
    prog->elements[0].weight = tpl.oneRepMaxRatio * oneRepMax;
    prog->elements[0].reps   = tpl.reps;
    prog->elements[0].amrap  = tpl.amrep;
    return prog;
}
