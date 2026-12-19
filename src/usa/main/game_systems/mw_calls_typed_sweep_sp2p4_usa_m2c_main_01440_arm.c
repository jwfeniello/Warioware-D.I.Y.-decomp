/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyGameObjectOrder main_02030260_usa_m2c_sweep_sp2p4_natural
#define StampShippedGame main_020307fc_usa_m2c_sweep_sp2p4_byte
#define IsObjectRuleSlotUsed main_02030a34_usa_m2c_sweep_sp2p4_byte
#define gSaveManager target_021a2d24
#define ReadBackupChipId target_020075e0
#define MakeBrandCode target_0202dba0
#define BuildGamePreviewTiles target_02031678
#define MI_CpuCopy8 target_020956d8
#define gBackupDevice target_0219f920
#define gSaveOwnerMac target_021a2d7a
#define CountRuleActions target_0202de40
#define IsObjectSlotUsed target_02030964
/* NAMES END */
#include "wwdiy/microgame_engine.h"
#include "wwdiy/save.h"

void ReadBackupChipId();
void MakeBrandCode();
void BuildGamePreviewTiles();
void MI_CpuCopy8();
extern int gBackupDevice;
extern SaveManager gSaveManager;
extern u8 gSaveOwnerMac[6];              /* gSaveManager.record.ownerMac */
int CountRuleActions();
int IsObjectSlotUsed();

/* Older version, not used by the build (the current one is in
 * mw_calls_typed_main_usa_720_1_arm.c): copies the object order of a game. */
int CopyGameObjectOrder(int dest, int source) {
    int place;
    signed char object;
    signed char *to;

    if (source == 0) {
        return 0;
    }
    place = 0;
    do {
        object = ((signed char *)(source + place))[GAME_OBJECT_ORDER];
        to = (signed char *)(dest + place + 0xE000);  /* the retail code splits the offset this way */
        place += 1;
        to[GAME_OBJECT_ORDER - 0xE000] = object;
    } while (place < MICROGAME_OBJECTS);
    return 1;
}

/* The settings of a game's song (the MusicSong header of wwdiy/music.h). */
#define SONG_OPTION (GAME_SONG + 0)
#define SONG_TEMPO (GAME_SONG + 1)
#define SONG_PATTERN_COUNT (GAME_SONG + 2)
#define SONG_PATTERN_SLOTS (GAME_SONG + 6)
#define SONG_TEMPO_120 6                   /* MUSIC_TEMPO_DEFAULT */

/* Fills in the header of a game that is shipped: who made it, its package
 * number and the day. A game made from a built-in one counts as the player's
 * own. Also puts the song's settings back to their defaults and draws the
 * preview picture, with `seed` for its random start positions. */
void StampShippedGame(CreationHeader *game, int number, int seed, u16 day) {
    MI_CpuCopy8(gSaveOwnerMac, game->authorMac, 6);
    game->authorCreatedDay = gSaveManager.record.createdDay;
    game->authorSaveId = gSaveManager.record.saveId;
    ReadBackupChipId(&gBackupDevice, game->deviceId);
    if (game->origin == CREATION_BUILTIN) {
        game->origin = CREATION_OWN;
    }
    game->previewSeed = seed;
    MakeBrandCode(game);
    game->addedDay = day;
    game->shippedDay = day;
    game->number = number;
    ((u8 *)game)[SONG_PATTERN_COUNT] = 1;
    ((u8 *)game)[SONG_PATTERN_SLOTS] = 1;
    ((u8 *)game)[SONG_TEMPO] = SONG_TEMPO_120;
    ((u8 *)game)[SONG_OPTION] = 0;
    BuildGamePreviewTiles(game);
}

/* Whether rule `rule` of an existing object has an action. */
int IsObjectRuleSlotUsed(u8 *game, int object, int rule) {
    int used;

    if (IsObjectSlotUsed() == 0) {         /* (game, object), still in their registers */
        return 0;
    }
    if ((rule >= 0) && (rule < MICROGAME_RULES)) {
        if (CountRuleActions(&((SavedRules *)(game + GAME_RULES))->objects[object].rules[rule]) != 0) {
            used = 1;
        } else {
            used = 0;
        }
        return used;
    }
    return 0;
}
