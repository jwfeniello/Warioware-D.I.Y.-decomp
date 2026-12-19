/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MarkGamePatternEdited main_0202ec8c_usa_body
#define CopyGameBackground main_0202efe4_usa_call
#define ClearGameB main_0203029c_usa_call
#define ClearGameBackground main_020302c0_usa_call
#define ClearAllGameObjects main_020302ec_usa_call
#define DeleteObjectAnimation main_0203039c_usa_call
#define ClearAllObjectsRules main_02030688_usa_call
#define ClearAllWinConditions main_0203075c_usa_call
#define ClearGameCommand main_020307c4_usa_body
#define MarkGamePartUnpainted main_020307e8_usa_body
#define GetObjectName main_02030f94_usa_call
#define SetObjectSize main_02030fd8_usa_body
#define CountUsedObjectSlots main_0203137c_usa_call
#define CountActiveMicrogameObjects main_020313b4_usa_call
#define CountObjectArts main_02031408_usa_call
#define GetGameBackground main_02031490_usa
#define GetObjectFrameTiles_02031498 main_02031498_usa_call
#define GetObjectFrameTiles_020314c0 main_020314c0_usa_call
#define GetArtBlockPixels main_020314e8_usa_body
#define GetFirstObjectFrameTiles main_02031504_usa_call
#define GetGamePreview main_0203152c_usa
#define GetGameSongVolume main_02031560_usa_body
#define GetGameSongPan main_02031570_usa_body
#define GetGameSongInstrument main_02031580_usa_body
#define IsObjectSlotUsed target_02030964
#define MIi_CpuClearFast target_02095568
#define GetObjectFrameTile target_020310dc
#define GetObjectArtFrameCount target_02031458
#define DeleteObjectArt target_02030328
#define InitGameSongPatterns target_020304f0
#define ClearAllObjectRules target_0203064c
#define ClearWinConditionGroup target_02030708
#define IsObjectRuleSlotUsed target_02030a34
#define FirstObjectFrameTile target_02031118
#define CompactObjectArtBlocks target_02031728
#define MIi_CpuCopyFast target_020955c4
/* NAMES END */
#include "wwdiy/microgame_engine.h"
#include "wwdiy/music.h"

void DeleteObjectArt(u8 *game, int object);
void InitGameSongPatterns(u8 *game);
void ClearAllObjectRules(u8 *game, int object);
void ClearWinConditionGroup(u8 *game, int group);
int IsObjectSlotUsed(u8 *game, int object);
int IsObjectRuleSlotUsed(u8 *game, int object, int rule);
int GetObjectFrameTile(u8 *game, int object, int art, int frame);
int FirstObjectFrameTile(u8 *game, int object);
int GetObjectArtFrameCount(u8 *game, int object, int art);
void CompactObjectArtBlocks(u8 *game);
void MIi_CpuClearFast(unsigned int value, void *destination, unsigned int size);
void MIi_CpuCopyFast(const void *source, void *destination, unsigned int size);

#define GAME_OBJECT(game, object) (&((SavedObject *)((game) + GAME_OBJECT_RECORDS))[object])
#define GAME_PATTERN(game, pattern) (&((MusicSong *)((game) + GAME_SONG))->patterns[pattern])
#define GAME_BACKGROUND_SIZE (GAME_BACKGROUND_WORDS * 4)
/* Two pixels of the empty background's colour, 0xe, in every byte. */
#define BLANK_BACKGROUND_PIXELS 0xEEEEEEEE
#define NO_BLOCK (-1)

/* Marks a pattern of the game's song as no longer blank, when the music editor
 * is opened on it (InitBlankMusicPattern sets the byte). */
int MarkGamePatternEdited(u8 *game, int pattern)
{
    GAME_PATTERN(game, pattern)->extra[1] = 0;
    return 1;
}

/* Copies the background of another game. */
void CopyGameBackground(u8 *game, const u8 *source)
{
    MIi_CpuCopyFast(source + GAME_BACKGROUND, game + GAME_BACKGROUND, GAME_BACKGROUND_SIZE);
    game[GAME_NO_BACKGROUND] = 0;
}

/* A second copy of ClearGame: makes the game a blank one. */
void ClearGameB(u8 *game)
{
    MIi_CpuClearFast(0, game, GAME_SIZE);
    InitGameSongPatterns(game);
}

/* Takes the background of a game away. */
void ClearGameBackground(u8 *game)
{
    MIi_CpuClearFast(BLANK_BACKGROUND_PIXELS, game + GAME_BACKGROUND, GAME_BACKGROUND_SIZE);
    game[GAME_NO_BACKGROUND] = 1;
}

/* Deletes all objects of a game and their pictures. */
void ClearAllGameObjects(u8 *game)
{
    int object;

    MIi_CpuClearFast(0, game + GAME_ART_BLOCKS, GAME_ART_BLOCK_COUNT * GAME_ART_BLOCK_SIZE);
    for (object = 0; object < MICROGAME_OBJECTS; ++object) {
        DeleteObjectArt(game, object);
    }
}

/* Deletes one art of an object, and its pictures from the art blocks. Returns
 * 0 when there is none. */
int DeleteObjectAnimation(u8 *game, int object, int art)
{
    if (IsObjectSlotUsed(game, object) == 0) {
        return 0;
    }
    if (GetObjectArtFrameCount(game, object, art) == 0) {
        return 0;
    }
    GAME_OBJECT(game, object)->arts[art].frameCount = 0;
    CompactObjectArtBlocks(game);
    return 1;
}

/* Clears the rules of all objects. */
void ClearAllObjectsRules(u8 *game)
{
    int object;

    for (object = 0; object < MICROGAME_OBJECTS; ++object) {
        ClearAllObjectRules(game, object);
    }
}

/* Clears all win conditions. */
void ClearAllWinConditions(u8 *game)
{
    int group;

    for (group = 0; group < MICROGAME_WIN_GROUPS; ++group) {
        ClearWinConditionGroup(game, group);
    }
}

/* Clears the command the player sees when the game starts ("Dodge!"). */
void ClearGameCommand(u8 *game)
{
    int i;

    for (i = 0; i < GAME_COMMAND_BYTES; ++i) {
        (game + i)[GAME_COMMAND] = 0;
    }
}

/* Marks a part of a job's game as still to be painted (undoes
 * MarkGamePartPainted). */
void MarkGamePartUnpainted(u8 *game, int part)
{
    (game + part)[GAME_PART_UNPAINTED] = 1;
}

/* The name of an object, with its end made sure of; null when the object does
 * not exist. */
u8 *GetObjectName(u8 *game, int object)
{
    if (!IsObjectSlotUsed(game, object)) {
        return 0;
    }
    GAME_OBJECT(game, object)->name[18] = 0;
    /* &GAME_OBJECT(game, object)->name; the retail code adds the offsets in
     * this order. */
    return game + (GAME_OBJECT_RECORDS + OFFSET_OF(SavedObject, name)) + object * GAME_OBJECT_RECORD_SIZE;
}

/* Sets the size of an object's art: (size + 1) * 16 pixels square. */
void SetObjectSize(u8 *game, int object, u8 size)
{
    GAME_OBJECT(game, object)->size = size;
}

/* The number of objects that exist. */
int CountUsedObjectSlots(u8 *game)
{
    int count = 0;
    int object;

    for (object = 0; object < MICROGAME_OBJECTS; ++object) {
        if (IsObjectSlotUsed(game, object)) {
            ++count;
        }
    }
    return count;
}

/* The number of objects that take part in the game: those that exist and have
 * a start state (rule 0). */
int CountActiveMicrogameObjects(u8 *game)
{
    int count = 0;
    int object;

    for (object = 0; object < MICROGAME_OBJECTS; ++object) {
        if (IsObjectSlotUsed(game, object) && IsObjectRuleSlotUsed(game, object, 0)) {
            ++count;
        }
    }
    return count;
}

/* The number of arts an object has. */
int CountObjectArts(u8 *game, int object)
{
    int count;
    int art;

    if (!IsObjectSlotUsed(game, object)) {
        return 0;
    }
    count = 0;
    for (art = 0; art < MICROGAME_ARTS; ++art) {
        if (GetObjectArtFrameCount(game, object, art) >= 1) {
            ++count;
        }
    }
    return count;
}

/* The pixels of the background. */
u8 *GetGameBackground(u8 *game)
{
    return game + GAME_BACKGROUND;
}

/* The pixels of one frame of an object's art, its first art block; null when
 * there is no such frame. The second function is a copy of the first. */
u8 *GetObjectFrameTiles_02031498(u8 *game, int object, int art, int frame)
{
    int block = GetObjectFrameTile(game, object, art, frame);

    if (block == NO_BLOCK) {
        return 0;
    }
    return game + GAME_ART_BLOCKS + block * GAME_ART_BLOCK_SIZE;
}

u8 *GetObjectFrameTiles_020314c0(u8 *game, int object, int art, int frame)
{
    int block = GetObjectFrameTile(game, object, art, frame);

    if (block == NO_BLOCK) {
        return 0;
    }
    return game + GAME_ART_BLOCKS + block * GAME_ART_BLOCK_SIZE;
}

/* The pixels of an art block; null for block -1. */
u8 *GetArtBlockPixels(u8 *game, int block)
{
    if (block == NO_BLOCK) {
        return 0;
    }
    return game + GAME_ART_BLOCKS + block * GAME_ART_BLOCK_SIZE;
}

/* The picture that stands for an object in lists and on buttons: the first
 * frame of its first art. Null when it has none. */
u8 *GetFirstObjectFrameTiles(u8 *game, int object)
{
    int block = FirstObjectFrameTile(game, object);

    if (block == NO_BLOCK) {
        return 0;
    }
    return game + GAME_ART_BLOCKS + block * GAME_ART_BLOCK_SIZE;
}

/* The game's thumbnail (BuildGamePreviewTiles makes it). */
u8 *GetGamePreview(u8 *game)
{
    return game + GAME_PREVIEW;
}

/* The volume index, the pan index and the instrument (the drum kit, for
 * MUSIC_RHYTHM_TRACK) of a track of the game's song. */
int GetGameSongVolume(u8 *game, int track)
{
    return (u8)GAME_PATTERN(game, 0)->volume[track];
}

int GetGameSongPan(u8 *game, int track)
{
    return (u8)GAME_PATTERN(game, 0)->pan[track];
}

int GetGameSongInstrument(u8 *game, int track)
{
    return (u8)GAME_PATTERN(game, 0)->instrument[track];
}
