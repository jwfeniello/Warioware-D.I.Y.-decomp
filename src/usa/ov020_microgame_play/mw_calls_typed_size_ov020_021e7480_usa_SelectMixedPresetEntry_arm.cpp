/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectListedAndSavedRound ov020_021e7480_usa_SelectMixedPresetEntry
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

#define START_TEMPO 160
#define TEMPO_STEP 4
#define TEMPO_MIN 120
#define TEMPO_MAX 240

/* Round selector of set 19: the 40 built-in games of gListedGames and the
 * games in the save's first 90 game slots, refilled and shuffled at the
 * start and whenever round reaches a multiple of the count. The tempo
 * starts at 160 and rises 4 per game, up to 240. */
extern "C" void SelectListedAndSavedRound(PlayRoundList *list) {
  int round = list->scene->gamesPlayed;
  if (round == 0)
    gPlayTempo = START_TEMPO;
  else
    gPlayTempo += TEMPO_STEP;
  ClampInt(&gPlayTempo, TEMPO_MIN, TEMPO_MAX);
  if (round == 0 || (list->count && round % list->count == 0)) {
    list->count = 0;
    for (int i = 0; i < PLAY_LISTED_GAMES; i++) {
      list->entries[list->count].kind = PLAY_ROUND_BUILTIN;
      list->entries[list->count++].id = gListedGames[i];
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
  int n = round % list->count;
  list->selectedKind = list->entries[list->order[n]].kind;
  list->selectedId = list->entries[list->order[n]].id;
}
