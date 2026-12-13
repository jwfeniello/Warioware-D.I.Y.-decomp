/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplyTempoRule48C ov020_021e62c4_usa_m2c
#define ApplyTempoRule48A ov020_021e5b2c_usa_m2c
#define ApplyTempoRulePerCycle ov020_021e57ac_usa_m2c
#define ApplyTempoRule48B ov020_021e5ef8_usa_m2c
#define ApplyTempoRule47 ov020_021e53e0_usa_m2c
#define ClampInt target_021e4fac
/* NAMES END */
#include "wwdiy/microgame_play.h"

#define MIN_TEMPO 120
#define MAX_TEMPO 240

void ClampInt(int *value, int min, int max);

/* Tempo rule of a round set (the selectors call it with the round number
 * gamesPlayed, the set size, the index in the set and the cycle = round /
 * size):
 * - the first game of every cycle after the first: +10 bpm in cycle 1,
 *   +24 later;
 * - games 4 and 8 of the first two cycles: +10 and the speed-up screen;
 * - the last game of every cycle: the boss game, -20;
 * - any other game from cycle 2 on: +4.
 * The tempo stays within 120..240. The goto keeps the retail branch
 * layout. */
void ApplyTempoRule48C(PlayRoundList *list, unsigned round, int count, unsigned index, unsigned cycle) {
    if ((round != 0) && (index == 0)) {
        if (cycle == 1) {
            gPlayTempo += 10;
        } else {
            gPlayTempo += 24;
        }
    } else {
        if ((index != 4) && (index != 8)) {
            goto last;
        }
        if (cycle <= 1U) {
            list->speedUp = 1;
            gPlayTempo += 10;
        } else {
last:
            if (index == (count - 1)) {
                list->boss = 1;
                gPlayTempo -= 20;
            } else if ((int) cycle >= 2) {
                gPlayTempo += 4;
            }
        }
    }
    ClampInt(&gPlayTempo, MIN_TEMPO, MAX_TEMPO);
}

/* The same rule as ApplyTempoRule48C. */
void ApplyTempoRule48A(PlayRoundList *list, unsigned round, int count, unsigned index, unsigned cycle) {
    if ((round != 0) && (index == 0)) {
        if (cycle == 1) {
            gPlayTempo += 10;
        } else {
            gPlayTempo += 24;
        }
    } else {
        if ((index != 4) && (index != 8)) {
            goto last;
        }
        if (cycle <= 1U) {
            list->speedUp = 1;
            gPlayTempo += 10;
        } else {
last:
            if (index == (count - 1)) {
                list->boss = 1;
                gPlayTempo -= 20;
            } else if ((int) cycle >= 2) {
                gPlayTempo += 4;
            }
        }
    }
    ClampInt(&gPlayTempo, MIN_TEMPO, MAX_TEMPO);
}

/* Tempo rule of a round set with a speed-up every cycle: the first game of
 * every cycle after the first shows the speed-up screen (while the tempo
 * is below 240) and adds 20 bpm in cycles 1 and 2, 30 later; the last
 * game of a cycle is the boss game (no tempo change). Within 120..240. */
void ApplyTempoRulePerCycle(PlayRoundList *list, unsigned round, int count, unsigned index, int cycle) {
    if ((round != 0) && (index == 0)) {
        if (gPlayTempo < MAX_TEMPO) {
            list->speedUp = 1;
        }
        if ((unsigned) (cycle - 1) <= 1U) {
            gPlayTempo += 20;
        } else {
            gPlayTempo += 30;
        }
    } else if (index == (count - 1)) {
        list->boss = 1;
    }
    ClampInt(&gPlayTempo, MIN_TEMPO, MAX_TEMPO);
}

/* The same rule as ApplyTempoRule48C. */
void ApplyTempoRule48B(PlayRoundList *list, unsigned round, int count, unsigned index, unsigned cycle) {
    if ((round != 0) && (index == 0)) {
        if (cycle == 1) {
            gPlayTempo += 10;
        } else {
            gPlayTempo += 24;
        }
    } else {
        if ((index != 4) && (index != 8)) {
            goto last;
        }
        if (cycle <= 1U) {
            list->speedUp = 1;
            gPlayTempo += 10;
        } else {
last:
            if (index == (count - 1)) {
                list->boss = 1;
                gPlayTempo -= 20;
            } else if ((int) cycle >= 2) {
                gPlayTempo += 4;
            }
        }
    }
    ClampInt(&gPlayTempo, MIN_TEMPO, MAX_TEMPO);
}

/* The rule of ApplyTempoRule48C with the speed-ups at games 4 and 7. */
void ApplyTempoRule47(PlayRoundList *list, unsigned round, int count, unsigned index, unsigned cycle) {
    if ((round != 0) && (index == 0)) {
        if (cycle == 1) {
            gPlayTempo += 10;
        } else {
            gPlayTempo += 24;
        }
    } else {
        if ((index != 4) && (index != 7)) {
            goto last;
        }
        if (cycle <= 1U) {
            list->speedUp = 1;
            gPlayTempo += 10;
        } else {
last:
            if (index == (count - 1)) {
                list->boss = 1;
                gPlayTempo -= 20;
            } else if ((int) cycle >= 2) {
                gPlayTempo += 4;
            }
        }
    }
    ClampInt(&gPlayTempo, MIN_TEMPO, MAX_TEMPO);
}
