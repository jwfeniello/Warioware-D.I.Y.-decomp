/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectListedRound ov020_021e6e74_usa_SelectPresetRoundEntry
#define ShuffleIndexes target_021e5384
#define ClampInt target_021e4fac
/* NAMES END */
#include "wwdiy/microgame_play.h"
extern "C" {
void ShuffleIndexes(RandomState *, int *order, int count);
void ClampInt(int *value, int min, int max);
}

#define START_TEMPO 160
#define TEMPO_STEP 5
#define TEMPO_MIN 120
#define TEMPO_MAX 260

/* Round selector of set 6: the 40 built-in games of gListedGames, refilled
 * and shuffled at the start and whenever round reaches a multiple of the
 * count. The tempo starts at 160 and rises 5 per game, up to 260. */
extern "C" void SelectListedRound(PlayRoundList *list) {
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
    for (int i = 0; i < list->count; i++)
      list->order[i] = i;
    ShuffleIndexes(&gRandom, list->order, list->count);
  }
  int n = round % list->count;
  list->selectedKind = list->entries[list->order[n]].kind;
  list->selectedId = list->entries[list->order[n]].id;
}
