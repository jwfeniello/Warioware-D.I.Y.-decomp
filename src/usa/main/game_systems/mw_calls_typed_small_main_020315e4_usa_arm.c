/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetGameCommand main_020315e4_usa_body
#define GetArtBlocksPerFrame main_02031868_usa_body
#define GetSongLengthSeconds main_02031e90_usa_call
#define InitRecordArchive main_02031f18_usa_call
#define MarkRecordPatternEdited main_02031f8c_usa_body
#define ResetWorkComic main_020321e4_usa_call
#define GetComicPanel main_02032274_usa_body
#define PauseDisplayStub main_020322a8_usa_call
#define ResumeDisplayStub main_020322ac_usa_call
#define ClampDecodedRuleField main_020322b0_usa_call
#define DestructDisplaySprite main_0203237c_usa_call
#define DeleteDisplaySprite main_0203239c_usa_call
#define SetDisplaySpriteStartArt main_02032fd8_usa_call
#define UpdateDisplaySpriteFrame main_02033140_usa_call
#define ResumeMicrogameDisplay main_02033898_usa_call
#define DrawMicrogameDisplayBackground main_02033b08_usa_call
#define SetMicrogameDisplayLayer main_02033bc8_usa_body
#define IsTouchInPlayArea main_02033bd8_usa_call
#define GetMicrogameTouchX main_02033c4c_usa_call
#define GetMicrogameTouchY main_02033c68_usa_call
#define StopMicrogameDisplaySounds main_02033ed4_usa_call
#define ReloadMicrogameDisplayArt main_020343ac_usa_call
#define QueueObjectTiles main_02034408_usa_call
#define DeleteDisplayBase main_02034640_usa_call
#define GetTouchPosition target_020059b4
#define NNS_SndPlayerStopSeqByPlayerNo target_0208c240
#define OperatorDelete_02002878 target_02002878
#define DestructSoundPlayer target_02005b70
#define DestructMotion target_0200cd04
#define MI_CpuCopy8 target_020956d8
#define WasTouchPressed target_020059d8
#define CopyToVram target_020086d8
#define UploadSpriteTilesToVram target_020087c8
#define SetControlVisibility target_0200ea20
#define UploadTileLayer target_02016860
#define MapTileLayerToBg target_020169b0
#define ReadRuleBits target_0202d690
#define IsCreationHeaderValid target_0202da58
#define IsObjectSlotUsed target_02030964
#define GetObjectSize target_02030fec
#define GetObjectFrameTile target_020310dc
#define GetArtBlockPixels target_020314e8
#define GetObjectRule target_02031590
#define InitBlankRecord target_02031ebc
#define LoadMicrogameDisplayBackground target_0203416c
#define BuildObjectAnimationTiles target_02034190
#define _s32_div_f target_020b3f68
/* NAMES END */
#include "wwdiy/comic_home.h"
#include "wwdiy/display.h"
#include "wwdiy/microgame_engine.h"
#include "wwdiy/music.h"
#include "wwdiy/save.h"
#include "wwdiy/system.h"

extern u8 target_020b7d00[];               /* gCreationMagic, "DSMIO_S" */

void OperatorDelete_02002878(void *object);
TouchSample *GetTouchPosition(TouchInput *input);
int WasTouchPressed(TouchInput *input);
void DestructSoundPlayer(u8 *sound);
void CopyToVram(unsigned int target, const void *source, int offset, unsigned int size);
void UploadSpriteTilesToVram(unsigned int target, const void *source, int offset, unsigned int size, int extra);
void DestructMotion(u8 *motion);        /* the motion's destructor */
void SetControlVisibility(u8 *control, int visible);
void UploadTileLayer(u8 *layer);
void MapTileLayerToBg(u8 *layer, int x, int y, int palette, int clear, int flipX, int flipY);
int ReadRuleBits(const u8 *data, int bit, int width);
int IsCreationHeaderValid(const CreationHeader *creation);
int IsObjectSlotUsed(u8 *game, int object);
int GetObjectSize(u8 *game, int object);
int GetObjectFrameTile(u8 *game, int object, int art, int frame);
u8 *GetArtBlockPixels(u8 *game, int block);
SavedRule *GetObjectRule(u8 *game, int object, int rule);
void InitBlankRecord(CreationHeader *record);
void target_02033140(DisplaySprite *sprite);   /* UpdateDisplaySpriteFrame, below */
void LoadMicrogameDisplayBackground(MicrogameDisplay *display);
void BuildObjectAnimationTiles(MicrogameDisplay *display);
void NNS_SndPlayerStopSeqByPlayerNo(int player, int fadeFrames);
void MI_CpuCopy8(const void *source, void *destination, unsigned int size);
int _s32_div_f(int numerator, int denominator);

/* The command the player sees when a game starts ("Dodge!"), with its end made
 * sure of. */
u8 *GetGameCommand(u8 *game)
{
    game[GAME_COMMAND + GAME_COMMAND_BYTES - 1] = 0;
    return game + GAME_COMMAND;
}

/* The art blocks one frame of an object takes: its art is size + 1 blocks of
 * 16 pixels wide and high. */
u16 GetArtBlocksPerFrame(unsigned int size)
{
    return (size + 1) * (size + 1);
}

/* How long a song plays, in whole seconds: its patterns have 8 beats. */
int GetSongLengthSeconds(const MusicSong *song)
{
    return (u8)_s32_div_f(MUSIC_BEATS * 60 * (u8)song->pattern_count, MUSIC_TEMPO_BPM((u8)song->tempo));
}

/* Makes an empty record in the buffer, made by the save with the given MAC
 * address, creation day and id. Returns 0 and changes nothing when the buffer
 * already holds a creation. */
int InitRecordArchive(CreationHeader *record, const u8 *authorMac, u16 authorCreatedDay, unsigned int authorSaveId)
{
    if (IsCreationHeaderValid(record)) {
        return 0;
    }
    InitBlankRecord(record);
    MI_CpuCopy8(target_020b7d00, record->magic, 8);
    record->version = CREATION_VERSION;
    record->version2 = CREATION_VERSION;
    record->kind = SAVE_KIND_RECORD;
    MI_CpuCopy8(authorMac, record->authorMac, 6);
    record->authorCreatedDay = authorCreatedDay;
    record->authorSaveId = authorSaveId;
    return 1;
}

/* A saved record: the header and the song. */
typedef struct SavedRecord {
    CreationHeader header;
    MusicSong song;
} SavedRecord;

/* Marks a pattern of a record's song as no longer blank, when the music editor
 * is opened on it (see MarkGamePatternEdited). */
int MarkRecordPatternEdited(SavedRecord *record, int pattern)
{
    record->song.patterns[pattern].extra[1] = 0;
    return 1;
}

/* Called for a comic that was shipped, where a game and a record have their
 * marks reset (ResetWorkGame, ResetWorkRecord): a comic has none. */
void ResetWorkComic(void)
{
}

/* The pixels of one of a comic's four panels. */
u8 *GetComicPanel(ComicData *comic, int panel)
{
    return comic->panels[panel];
}

/* IPetitImp's vtable slots 5 and 6 (gDisplayInterfaceVtable), pausing and resuming the
 * display: a display that does not override them has nothing to do. */
void PauseDisplayStub(void)
{
}

void ResumeDisplayStub(void)
{
}

/* `value` kept between `min` and `max`; the reader of a game's rules
 * (DecodeMicrogameRulesAndInitializeObjects) uses it. */
unsigned int ClampDecodedRuleField(unsigned int value, unsigned int min, unsigned int max)
{
    if (value < min) {
        value = min;
    }
    if (value > max) {
        value = max;
    }
    return value;
}

/* The destructor and deleting destructor of CPetitObject, the sprite of one
 * object of a game (ConstructDisplaySprite): only what every display object
 * has is freed. */
DisplayObject *DestructDisplaySprite(DisplayObject *sprite)
{
    DestructSoundPlayer(sprite->sound);
    DestructMotion(sprite->motion);
    return sprite;
}

DisplayObject *DeleteDisplaySprite(DisplayObject *sprite)
{
    DestructSoundPlayer(sprite->sound);
    DestructMotion(sprite->motion);
    OperatorDelete_02002878(sprite);
    return sprite;
}

/* Shows an object of a game in the art it starts the game with, from the first
 * frame; hides the sprite when there is no such object. */
void SetDisplaySpriteStartArt(DisplaySprite *sprite, u8 *game, int object)
{
    sprite->game = game;
    sprite->object = object;
    sprite->frame = 0;
    sprite->elapsed = 0;
    if (game != 0 && IsObjectSlotUsed(game, object)) {
        SavedRule *start = GetObjectRule(sprite->game, object, 0);
        unsigned int art = ReadRuleBits(start->actions[0].bits, START_ART_BIT, START_ANIMATION_WIDTH);

        if (art > MICROGAME_ARTS - 1) {
            art = MICROGAME_ARTS - 1;
        }
        sprite->art = art;
        sprite->shown = 1;
    } else {
        sprite->art = -1;
        sprite->shown = 0;
    }
    target_02033140(sprite);
}

/* Looks up the picture a sprite has to show: the art block of its frame, that
 * block's pixels and the size. */
void UpdateDisplaySpriteFrame(DisplaySprite *sprite)
{
    int size;

    if (sprite->game != 0) {
        sprite->block = GetObjectFrameTile(sprite->game, sprite->object, sprite->art, sprite->frame);
        sprite->pixels = GetArtBlockPixels(sprite->game, sprite->block);
        size = GetObjectSize(sprite->game, sprite->object);
    } else {
        size = 0;
        sprite->block = 0;
        sprite->pixels = 0;
    }
    sprite->size = size;
}

/* Display slot 6 (resume): shows the confetti again. */
void ResumeMicrogameDisplay(MicrogameDisplay *display)
{
    if (display->particles != 0) {
        SetControlVisibility(display->particles, 1);
    }
}

/* Display slot 9: puts the background on its BG, at (32, 32) of the screen. */
void DrawMicrogameDisplayBackground(MicrogameDisplay *display)
{
    MapTileLayerToBg(display->backgroundLayer, DISPLAY_SCREEN_OFFSET / 8, DISPLAY_SCREEN_OFFSET / 8,
                     display->bgPalette, 1, display->flipX, display->flipY);
}

/* Display slot 11: which place an object has in the drawing order. */
void SetMicrogameDisplayLayer(MicrogameDisplay *display, int object, u8 order)
{
    display->sprites[object].drawOrder = order;
}

/* The play area, in pixels of the screen. */
#define PLAY_LEFT DISPLAY_SCREEN_OFFSET
#define PLAY_TOP DISPLAY_SCREEN_OFFSET
#define PLAY_RIGHT (PLAY_LEFT + 192)
#define PLAY_BOTTOM (PLAY_TOP + 128)

/* Display slots 12 to 14: whether the stylus is down inside the play area, and
 * the touch point there. */
int IsTouchInPlayArea(void)
{
    if (GetTouchPosition(&gTouchInput)->x < PLAY_LEFT) {
        return 0;
    }
    if (GetTouchPosition(&gTouchInput)->x >= PLAY_RIGHT) {
        return 0;
    }
    if (GetTouchPosition(&gTouchInput)->y < PLAY_TOP) {
        return 0;
    }
    if (GetTouchPosition(&gTouchInput)->y < PLAY_BOTTOM) {
        return WasTouchPressed(&gTouchInput);
    }
    return 0;
}

int GetMicrogameTouchX(void)
{
    return GetTouchPosition(&gTouchInput)->x - PLAY_LEFT;
}

int GetMicrogameTouchY(void)
{
    return GetTouchPosition(&gTouchInput)->y - PLAY_TOP;
}

#define SOUND_STOP_FRAMES 30               /* half a second */

/* Display slot 16, when the game's time is over: fades out the song and the
 * sounds. */
void StopMicrogameDisplaySounds(void)
{
    int track;

    for (track = 0; track < MUSIC_MELODIC_TRACKS; ++track) {
        NNS_SndPlayerStopSeqByPlayerNo(track + DISPLAY_NOTE_PLAYER, SOUND_STOP_FRAMES);
    }
    NNS_SndPlayerStopSeqByPlayerNo(DISPLAY_DRUM_PLAYER, SOUND_STOP_FRAMES);
    NNS_SndPlayerStopSeqByPlayerNo(DISPLAY_SOUND_PLAYER, SOUND_STOP_FRAMES);
}

/* Draws the pictures of the display's game anew, after they were edited: the
 * background and the art of all objects go to VRAM at once. */
void ReloadMicrogameDisplayArt(MicrogameDisplay *display)
{
    if (display->game != 0) {
        LoadMicrogameDisplayBackground(display);
        BuildObjectAnimationTiles(display);
        UploadTileLayer(display->backgroundLayer);
        CopyToVram(GRAPHICS_MAIN_ENGINE | GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ, display->objectTiles,
                   DISPLAY_OBJECT_TILES_VRAM, DISPLAY_OBJECT_TILES_SIZE);
    }
}

/* Queues the art of all objects for the OBJ VRAM of `target`
 * (DISPLAY_TARGET_*). */
void QueueObjectTiles(MicrogameDisplay *display, int target)
{
    UploadSpriteTilesToVram(target, display->objectTiles, DISPLAY_OBJECT_TILES_VRAM, DISPLAY_OBJECT_TILES_SIZE, 0);
}

/* IPetitImp's deleting destructor. */
void *DeleteDisplayBase(void *display)
{
    OperatorDelete_02002878(display);
    return display;
}
