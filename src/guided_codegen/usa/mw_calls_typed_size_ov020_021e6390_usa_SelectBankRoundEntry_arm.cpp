/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectSavedSetRound ov020_021e6390_usa_SelectBankRoundEntry
#define ShuffleIndexes target_021e5384
#define GetSaveRecordTableEntry target_0202a41c
#define ClampInt target_021e4fac
#define ApplyTempoRule47 target_021e53e0
#define ApplyTempoRulePerCycle target_021e57ac
#define ApplyTempoRule48A target_021e5b2c
#define ApplyTempoRule48B target_021e5ef8
#define ApplyTempoRule48C target_021e62c4
/* NAMES END */
#include "wwdiy/microgame_play.h"
#include "wwdiy/save.h"
extern "C" {
extern SaveManager gSaveManager;
void ShuffleIndexes(RandomState *, int *order, int count);
/* SaveRecord.groupSlots[kind][slot]: nonzero when the slot holds a creation. */
int GetSaveRecordTableEntry(SaveManager *, int kind, int slot);
void ClampInt(int *value, int min, int max);
void ApplyTempoRule47(PlayRoundList *, int round, int size, int index, int cycle);
void ApplyTempoRulePerCycle(PlayRoundList *, int round, int size, int index, int cycle);
void ApplyTempoRule48A(PlayRoundList *, int round, int size, int index, int cycle);
void ApplyTempoRule48B(PlayRoundList *, int round, int size, int index, int cycle);
void ApplyTempoRule48C(PlayRoundList *, int round, int size, int index, int cycle);
}

/* The default tempo rule: +10 bpm every 5 games while below 220. */
#define TEMPO_STEP_GAMES 5
#define TEMPO_STEP 10
#define TEMPO_MIN 120
#define TEMPO_MAX 220

/* Round selector of sets 9-13: the games in the save's game slots of row
 * gPlaySet - 9 (slots (gPlaySet - 9) * 18 .. + 17), refilled and shuffled
 * at the start and whenever round reaches a multiple of their count.
 * gPlayRoundRule 0-4 applies the tempo rule (and cycle size) of built-in
 * set 0-4, including its boss round, which plays boss game 90 +
 * gPlayRoundRule; other values raise the tempo by 10 every 5 games. The
 * tempo stays within 120..220. */
extern "C" void SelectSavedSetRound(PlayRoundList *list) {
  int round = list->scene->gamesPlayed;
  switch (gPlayRoundRule) {
  case 0: {
    int index = round % 11;
    int cycle = round / 11;
    ApplyTempoRule47(list, round, 11, index, cycle);
    break;
  }
  case 1: {
    int index = round % 13;
    int cycle = round / 13;
    ApplyTempoRulePerCycle(list, round, 13, index, cycle);
    break;
  }
  case 2: {
    int index = round % 12;
    int cycle = round / 12;
    ApplyTempoRule48A(list, round, 12, index, cycle);
    break;
  }
  case 3: {
    int index = round % 12;
    int cycle = round / 12;
    ApplyTempoRule48B(list, round, 12, index, cycle);
    break;
  }
  case 4: {
    int index = round % 13;
    int cycle = round / 13;
    ApplyTempoRule48C(list, round, 13, index, cycle);
    break;
  }
  default:
    if (round != 0 && round % TEMPO_STEP_GAMES == 0 && gPlayTempo < TEMPO_MAX) {
      list->speedUp = 1;
      gPlayTempo += TEMPO_STEP;
    }
    break;
  }
  ClampInt(&gPlayTempo, TEMPO_MIN, TEMPO_MAX);
  if (round == 0 || (list->count && round % list->count == 0)) {
    list->count = 0;
    for (int i = (gPlaySet - PLAY_SET_SAVED_FIRST) * PLAY_ROUND_SET_GAMES;
         i < (gPlaySet - PLAY_SET_SAVED_FIRST + 1) * PLAY_ROUND_SET_GAMES; i++) {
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
    list->selectedId = gPlayRoundRule + PLAY_ROUND_BOSS_FIRST;
  }
}
