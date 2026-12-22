#include "wwdiy/microgame_engine.h"
#include "wwdiy/save.h"
#include "wwdiy/decls/main_lib_nitro.h"

void ReadBackupChipId();
void MakeBrandCode();
void BuildGamePreviewTiles();
extern int gBackupDevice;
extern SaveManager gSaveManager;
extern u8 gSaveOwnerMac[6];              /* gSaveManager.record.ownerMac */
int CountRuleActions();
int IsObjectSlotUsed();

/* Older version, not used by the build (the current one is in
 * src/usa/main/game_systems/object_order_art_name.c): copies the object order of a game. */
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
