/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectNextRoundEntry ov020_021e4e28_usa_m2c_consensus_access_sweep_sp2p4_calls_s
#define SelectMixedRound target_021e7234
#define ClampInt target_021e4fac
#define SelectSet0Round target_021e50ac
#define SelectSet1Round target_021e54ac
#define SelectSet2Round target_021e582c
#define SelectSet3Round target_021e5bf8
#define SelectSet4Round target_021e5fc4
#define SelectSavedSetRound target_021e6390
#define SelectAllSetsRound target_021e667c
#define SelectListedRound target_021e6e74
#define SelectSavedRound target_021e6f9c
#define SelectFastSavedRound target_021e70f8
#define SelectListedAndSavedRound target_021e7480
/* NAMES END */
#include "wwdiy/microgame_play.h"

#define MIN_TEMPO 120
#define MAX_TEMPO 300

void ClampInt(int *value, int min, int max);
void SelectSet0Round(PlayRoundList *);
void SelectSet1Round(PlayRoundList *);
void SelectSet2Round(PlayRoundList *);
void SelectSet3Round(PlayRoundList *);
void SelectSet4Round(PlayRoundList *);
void SelectSavedSetRound(PlayRoundList *);
void SelectAllSetsRound(PlayRoundList *);
void SelectListedRound(PlayRoundList *);
void SelectSavedRound(PlayRoundList *);
void SelectFastSavedRound(PlayRoundList *);
void SelectMixedRound(PlayRoundList *);
void SelectListedAndSavedRound(PlayRoundList *);

/* Picks the next microgame of the session: clears the round list's flags,
 * then, for round-set sessions, runs the selector of the set (gPlaySet),
 * which chooses the microgame, sets the flags and changes the tempo. In
 * PLAY_MODE_THREE the tempo rises 60 bpm and in PLAY_MODE_TEMPO_RISE 5 bpm
 * after every game but the first. The tempo stays within 120..300. */
void SelectNextRoundEntry(PlayRoundList *list) {
    MicrogamePlay *play;

    list->speedUp = 0;
    list->boss = 0;
    list->flag6 = 0;
    play = list->scene;
    if (play == 0) {
        return;
    }
    switch (gPlayMode) {
    case PLAY_MODE_SETS_TO_BOSS:
    case PLAY_MODE_SETS:
        switch (gPlaySet) {
        default:
            break;
        case 0:
            SelectSet0Round(list);
            break;
        case 1:
            SelectSet1Round(list);
            break;
        case 2:
            SelectSet2Round(list);
            break;
        case 3:
            SelectSet3Round(list);
            break;
        case 4:
            SelectSet4Round(list);
            break;
        case 5:
            SelectAllSetsRound(list);
            break;
        case 6:
            SelectListedRound(list);
            break;
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
            SelectSavedSetRound(list);
            break;
        case 14:
            SelectSavedRound(list);
            break;
        case 15:
            SelectFastSavedRound(list);
            break;
        case 18:
            SelectMixedRound(list);
            break;
        case 19:
            SelectListedAndSavedRound(list);
            break;
        case 20:
            SelectMixedRound(list);
            break;
        }
        break;
    case PLAY_MODE_THREE:
        if (play->gamesPlayed != 0) {
            gPlayTempo += 60;
        }
        break;
    case PLAY_MODE_TEMPO_RISE:
        if (play->gamesPlayed != 0) {
            gPlayTempo += 5;
        }
        break;
    }
    ClampInt(&gPlayTempo, MIN_TEMPO, MAX_TEMPO);
}
