/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectSet0Round ov020_021e50ac_usa_SelectIntroductoryPresetRound
#define ShuffleIndexes target_021e5384
#define ApplyTempoRule47 target_021e53e0
/* NAMES END */
#include "wwdiy/microgame_play.h"
extern "C" {
void ShuffleIndexes(RandomState *, int *order, int count);
void ApplyTempoRule47(PlayRoundList *, int round, int size, int index, int cycle);
}

/* Games per cycle of round set 0; the last one is the boss game. */
#define CYCLE_GAMES 11

/* Round selector of built-in set 0: applies the "4 and 7" tempo rule
 * (ApplyTempoRule47), then at index 0, 4 and 7 of the first cycle fills the list with
 * the next group of the set's games (gSet0Group0-2), and at the start of
 * every later cycle with all 18; each time shuffled. Picks entry `index`
 * of the shuffled list, or the set's boss game (90 + gPlaySet) when the
 * rule made this the boss round. */
extern "C" void SelectSet0Round(PlayRoundList *list) {
  int round = list->scene->gamesPlayed;
  int index = round % CYCLE_GAMES;
  int cycle = round / CYCLE_GAMES;
  ApplyTempoRule47(list, round, CYCLE_GAMES, index, cycle);
  if (index == 0 && cycle == 0) {
    list->count = 0;
    for (int i = 0; i < 4; i++) {
      list->entries[list->count].kind = PLAY_ROUND_BUILTIN;
      list->entries[list->count++].id = gSet0Group0[i];
    }
    for (int i = 0; i < list->count; i++)
      list->order[i] = i;
    ShuffleIndexes(&gRandom, list->order, list->count);
  } else if (index == 4 && cycle == 0) {
    list->count = 0;
    for (int i = 0; i < 5; i++) {
      list->entries[list->count].kind = PLAY_ROUND_BUILTIN;
      list->entries[list->count++].id = gSet0Group1[i];
    }
    for (int i = 0; i < list->count; i++)
      list->order[i] = i;
    ShuffleIndexes(&gRandom, list->order, list->count);
  } else if (index == 7 && cycle == 0) {
    list->count = 0;
    for (int i = 0; i < 5; i++) {
      list->entries[list->count].kind = PLAY_ROUND_BUILTIN;
      list->entries[list->count++].id = gSet0Group2[i];
    }
    for (int i = 0; i < list->count; i++)
      list->order[i] = i;
    ShuffleIndexes(&gRandom, list->order, list->count);
  } else if (index == 0) {
    list->count = 0;
    for (int i = 0; i < PLAY_ROUND_SET_GAMES; i++) {
      list->entries[list->count].kind = PLAY_ROUND_BUILTIN;
      list->entries[list->count++].id = i;
    }
    for (int i = 0; i < list->count; i++)
      list->order[i] = i;
    ShuffleIndexes(&gRandom, list->order, list->count);
  }
  if (!list->boss) {
    int n = index % list->count;
    list->selectedKind = list->entries[list->order[n]].kind;
    list->selectedId = list->entries[list->order[n]].id;
  } else {
    list->selectedKind = PLAY_ROUND_BUILTIN;
    list->selectedId = gPlaySet + PLAY_ROUND_BOSS_FIRST;
  }
}
