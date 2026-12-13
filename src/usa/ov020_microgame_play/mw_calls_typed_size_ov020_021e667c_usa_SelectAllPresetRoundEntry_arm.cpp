/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectAllSetsRound ov020_021e667c_usa_SelectAllPresetRoundEntry
#define ShuffleIndexes target_021e5384
#define ClampInt target_021e4fac
/* NAMES END */
#include "wwdiy/microgame_play.h"
extern "C" {
void ShuffleIndexes(RandomState *, int *order, int count);
void ClampInt(int *value, int min, int max);
}

/* 13 games per cycle; the last is the boss game. */
#define CYCLE_GAMES 13
#define BOSS_INDEX 12
/* The cycles that bring in the sets' groups; from FIRST_FULL_ROUND
 * (= 3 * CYCLE_GAMES) on all built-in games are shuffled together. */
#define GROUP_CYCLES 3
#define FIRST_FULL_ROUND 39
#define TEMPO_MIN 120
#define TEMPO_MAX 240

/* Round selector of set 5, all five built-in sets. Tempo: +10 bpm at the
 * start of cycles 1-4 and +24 at later ones, +10 and the speed-up screen
 * at games 4 and 8 of cycles 0-4, -20 for the boss round (game 12), +4 for
 * any other game from cycle 5; within 120..240. Cycles 0, 1 and 2 play
 * group 0, 1 and 2 of every set (gSetNGroupM + n * 18), cycle 3 starts a
 * shuffle of all 90 built-in games, reshuffled whenever round - 39 reaches
 * a multiple of the count. The boss round plays boss game 90 + cycle % 5. */
extern "C" void SelectAllSetsRound(PlayRoundList *list) {
  int round = list->scene->gamesPlayed;
  int index = round % CYCLE_GAMES;
  int cycle = round / CYCLE_GAMES;
  if (round && index == 0) {
    if ((unsigned)(cycle - 1) <= 3)
      gPlayTempo += 10;
    else
      gPlayTempo += 24;
  } else if ((index == 4 || index == 8) && cycle <= 4) {
    list->speedUp = 1;
    gPlayTempo += 10;
  } else if (index == BOSS_INDEX) {
    list->boss = 1;
    gPlayTempo -= 20;
  } else if (cycle >= 5)
    gPlayTempo += 4;
  ClampInt(&gPlayTempo, TEMPO_MIN, TEMPO_MAX);
  if (index == 0 && cycle == 0) {
    list->count = 0;
    for (int i = 0; i < 4; i++) {
      list->entries[list->count].kind = PLAY_ROUND_BUILTIN;
      list->entries[list->count++].id = gSet0Group0[i] + 0;
    }
    for (int i = 0; i < 5; i++) {
      list->entries[list->count].kind = PLAY_ROUND_BUILTIN;
      list->entries[list->count++].id = gSet1Group0[i] + 1 * PLAY_ROUND_SET_GAMES;
    }
    for (int i = 0; i < 5; i++) {
      list->entries[list->count].kind = PLAY_ROUND_BUILTIN;
      list->entries[list->count++].id = gSet2Group0[i] + 2 * PLAY_ROUND_SET_GAMES;
    }
    for (int i = 0; i < 5; i++) {
      list->entries[list->count].kind = PLAY_ROUND_BUILTIN;
      list->entries[list->count++].id = gSet3Group0[i] + 3 * PLAY_ROUND_SET_GAMES;
    }
    for (int i = 0; i < 5; i++) {
      list->entries[list->count].kind = PLAY_ROUND_BUILTIN;
      list->entries[list->count++].id = gSet4Group0[i] + 4 * PLAY_ROUND_SET_GAMES;
    }
    for (int i = 0; i < list->count; i++)
      list->order[i] = i;
    ShuffleIndexes(&gRandom, list->order, list->count);
  } else if (index == 0 && cycle == 1) {
    list->count = 0;
    for (int i = 0; i < 5; i++) {
      list->entries[list->count].kind = PLAY_ROUND_BUILTIN;
      list->entries[list->count++].id = gSet0Group1[i] + 0;
    }
    for (int i = 0; i < 5; i++) {
      list->entries[list->count].kind = PLAY_ROUND_BUILTIN;
      list->entries[list->count++].id = gSet1Group1[i] + 1 * PLAY_ROUND_SET_GAMES;
    }
    for (int i = 0; i < 5; i++) {
      list->entries[list->count].kind = PLAY_ROUND_BUILTIN;
      list->entries[list->count++].id = gSet2Group1[i] + 2 * PLAY_ROUND_SET_GAMES;
    }
    for (int i = 0; i < 5; i++) {
      list->entries[list->count].kind = PLAY_ROUND_BUILTIN;
      list->entries[list->count++].id = gSet3Group1[i] + 3 * PLAY_ROUND_SET_GAMES;
    }
    for (int i = 0; i < 5; i++) {
      list->entries[list->count].kind = PLAY_ROUND_BUILTIN;
      list->entries[list->count++].id = gSet4Group1[i] + 4 * PLAY_ROUND_SET_GAMES;
    }
    for (int i = 0; i < list->count; i++)
      list->order[i] = i;
    ShuffleIndexes(&gRandom, list->order, list->count);
  } else if (index == 0 && cycle == 2) {
    list->count = 0;
    for (int i = 0; i < 5; i++) {
      list->entries[list->count].kind = PLAY_ROUND_BUILTIN;
      list->entries[list->count++].id = gSet0Group2[i] + 0;
    }
    for (int i = 0; i < 5; i++) {
      list->entries[list->count].kind = PLAY_ROUND_BUILTIN;
      list->entries[list->count++].id = gSet1Group2[i] + 1 * PLAY_ROUND_SET_GAMES;
    }
    for (int i = 0; i < 4; i++) {
      list->entries[list->count].kind = PLAY_ROUND_BUILTIN;
      list->entries[list->count++].id = gSet2Group2[i] + 2 * PLAY_ROUND_SET_GAMES;
    }
    for (int i = 0; i < 4; i++) {
      list->entries[list->count].kind = PLAY_ROUND_BUILTIN;
      list->entries[list->count++].id = gSet3Group2[i] + 3 * PLAY_ROUND_SET_GAMES;
    }
    for (int i = 0; i < 5; i++) {
      list->entries[list->count].kind = PLAY_ROUND_BUILTIN;
      list->entries[list->count++].id = gSet4Group2[i] + 4 * PLAY_ROUND_SET_GAMES;
    }
    for (int i = 0; i < list->count; i++)
      list->order[i] = i;
    ShuffleIndexes(&gRandom, list->order, list->count);
  } else if (index == 0 && cycle == 3) {
    list->count = 0;
    for (int i = 0; i < PLAY_ROUND_BUILTIN_GAMES; i++) {
      list->entries[list->count].kind = PLAY_ROUND_BUILTIN;
      list->entries[list->count++].id = i;
    }
    for (int i = 0; i < list->count; i++)
      list->order[i] = i;
    ShuffleIndexes(&gRandom, list->order, list->count);
  } else if ((round - FIRST_FULL_ROUND) % list->count == 0) {
    for (int i = 0; i < list->count; i++)
      list->order[i] = i;
    ShuffleIndexes(&gRandom, list->order, list->count);
  }
  if (!list->boss) {
    /* "<= GROUP_CYCLES - 1": "< GROUP_CYCLES" compiles differently. */
    if (cycle <= GROUP_CYCLES - 1) {
      int n = index % list->count;
      list->selectedKind = list->entries[list->order[n]].kind;
      list->selectedId = list->entries[list->order[n]].id;
      return;
    }
    int n = (round - FIRST_FULL_ROUND) % list->count;
    list->selectedKind = list->entries[list->order[n]].kind;
    list->selectedId = list->entries[list->order[n]].id;
    return;
  }
  list->selectedKind = PLAY_ROUND_BUILTIN;
  list->selectedId = cycle % 5 + PLAY_ROUND_BOSS_FIRST;
}
