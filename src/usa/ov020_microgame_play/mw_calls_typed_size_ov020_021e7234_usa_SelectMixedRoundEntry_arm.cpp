/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectMixedRound ov020_021e7234_usa_SelectMixedRoundEntry
#define ShuffleIndexes target_021e5384
#define GetSaveRecordTableEntry target_0202a41c
#define ClampInt target_021e4fac
/* NAMES END */

#include "wwdiy/microgame_play.h"
#include "wwdiy/save.h"
extern "C" {
extern SaveManager gSaveManager;
void ShuffleIndexes(RandomState *, int *order, int count);
/* SaveRecord.groupSlots[kind][slot]: nonzero when the slot holds a creation. */
int GetSaveRecordTableEntry(SaveManager *, int kind, int slot);
void ClampInt(int *value, int min, int max);
}

/* 13 games per cycle; the last is the boss game. */
#define CYCLE_GAMES 13
#define BOSS_INDEX 12
#define TEMPO_MIN 120
#define TEMPO_MAX 240

/* Round selector of sets 18 and 20: all 90 built-in games and the games in
 * the save's first 90 game slots, refilled and shuffled at the start and
 * whenever round reaches a multiple of the count. Tempo as in
 * SelectAllPresetRoundEntry: +10 bpm at the start of cycles 1-4 and +24
 * later, +10 and the speed-up screen at games 4 and 8 of cycles 0-4, -20
 * for the boss round (game 12), +4 for other games from cycle 5; within
 * 120..240. The boss round plays boss game 90 + cycle % 5. */
extern "C" void SelectMixedRound(PlayRoundList *list) {
  int round = list->scene->gamesPlayed;
  int index = round % CYCLE_GAMES, cycle = round / CYCLE_GAMES;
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
  if (round == 0 || (list->count && round % list->count == 0)) {
    list->count = 0;
    for (int i = 0; i < PLAY_ROUND_BUILTIN_GAMES; i++) {
      list->entries[list->count].kind = PLAY_ROUND_BUILTIN;
      list->entries[list->count++].id = i;
    }
    for (int i = 0; i < PLAY_ROUND_BUILTIN_GAMES; i++) {
      if (GetSaveRecordTableEntry(&gSaveManager, SAVE_KIND_GAME, i)) {
        list->entries[list->count].kind = PLAY_ROUND_SAVED;
        list->entries[list->count++].id = i;
      }
    }
    for (int i = 0; i < list->count; i++)
      list->order[i] = i;
    ShuffleIndexes(&gRandom, list->order, list->count);
  }
  if (!list->boss) {
    int n = round % list->count;
    list->selectedKind = list->entries[list->order[n]].kind;
    list->selectedId = list->entries[list->order[n]].id;
  } else {
    list->selectedKind = PLAY_ROUND_BUILTIN;
    list->selectedId = PLAY_ROUND_BOSS_FIRST + cycle % 5;
  }
}
