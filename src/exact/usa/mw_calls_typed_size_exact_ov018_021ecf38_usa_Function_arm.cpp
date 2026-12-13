/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EnterSongArrangementScene ov018_021ecf38_usa_Function
#define SetControlVisibility target_0200ea20
#define gArrangementHighlightedSlot target_021a2bf4
#define gMusicSong target_021a2c1c
#define gArrangementSelectedSlot target_021a2bfc
#define SetEntryAnimation target_02011960
#define SelectArrangementSlot target_021f6df4
#define IsPatternInUse target_021ed3c8
#define SetArrangementMode target_021f66a4
#define MoveArrangementPlaybackToSlot target_021f6550
#define gSaveWorkBuffer target_021a5d24
#define gShopRecordSong target_021a5e24
#define InitSongArrangementScene target_021ed9a0
#define ResetArrangementPlaybackView target_021f5fec
#define UpdateSongLengthTimeDigits target_021f38f0
#define UpdateTempoIndexDigits target_021f3698
#define GetMessageString target_0200c3cc
#define DrawEditorPromptBackground target_02038ca0
#define SeekKeyframeToEnd target_0200d3d8
#define GetArrangementBarY target_021f44b0
#define gArrangementOwnSong target_021a2bf8
#define gSaveManagerHigh target_021cad24
#define gMusicEditTrack target_021a2c48
#define gMessageBank target_021a2760
#define gArrangementLayoutX target_0220b5de
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

extern "C" void InitSongArrangementScene(ArrangementScene *);
extern "C" void ResetArrangementPlaybackView(ArrangementScene *);
extern "C" void SelectArrangementSlot(ArrangementScene *, s32, s32);
extern "C" void UpdateSongLengthTimeDigits(ArrangementScene *);
extern "C" void UpdateTempoIndexDigits(ArrangementScene *);
extern "C" void SetArrangementMode(ArrangementScene *, s32);
extern "C" void *GetMessageString(void *, s32);
extern "C" void DrawEditorPromptBackground(ArrangementScene *, void *, void *);
extern "C" void SeekKeyframeToEnd(void *);
extern "C" s32 IsPatternInUse(MusicSong *, s32);
extern "C" void SetEntryAnimation(void *, s32, s32);
extern "C" void MoveArrangementPlaybackToSlot(ArrangementScene *, s32);
extern "C" void SetControlVisibility(void *, s32);
extern "C" s32 GetArrangementBarY(ArrangementScene *, s32);

/* The scene manager (ArrangementScene.sceneManager), as far as used here:
 * the ids of the scenes entered before, last at [count - 1]. */
typedef struct SceneManager {
    u8 pad0[0x4C];
    s32 history[8];       /* 0x4C */
    s32 count;            /* 0x6C */
} SceneManager;

/* The 64-byte widget layout records of the arrangement scene start at
 * 0220b5dc (halfwords: +0 16, +2 x, +4 y, +8 animation). This view starts
 * at their x, as the retail code addresses it. */
typedef struct WidgetLayoutFromX {
    s16 x;
    s16 y;
    u8 pad4[0x40 - 4];
} WidgetLayoutFromX;

extern "C" u8 target_021a2b75;      /* probably the track copy mode (see below) */
extern "C" MusicSong *gMusicSong;
extern "C" s32 gArrangementSelectedSlot;     /* selected slot */
extern "C" u8 target_021a2b6b;
extern "C" s32 target_021a2c08;
extern "C" s32 gArrangementOwnSong;
extern "C" u8 gSaveManagerHigh[];    /* holds the current record's address at 0xB2C */
extern "C" u8 *target_021a2c20;     /* record whose song is shown */
extern "C" s32 gMusicEditTrack;
extern "C" s32 target_021a2c0c;     /* track copied in the track copy mode */
extern "C" s32 gArrangementHighlightedSlot;     /* highlighted slot in mode 5 */
extern "C" u8 target_021a2b6a;      /* tempo shown for the other song (GetCurrentSoundSelectionByte) */
extern "C" u8 target_021a2b60;      /* option shown for the other song (GetCurrentSoundSelectionValue) */
extern "C" u8 gSaveWorkBuffer[];    /* another record; its song is at +0x100 */
extern "C" u8 gShopRecordSong[];
extern "C" u8 gMessageBank[];
extern "C" WidgetLayoutFromX gArrangementLayoutX[];

#define RECORD_SONG_OFFSET 0x100   /* a record's song is at +0x100 */
#define SCENE_OTHER_SONG 10        /* previous scene that shows the other song */

/* Sets up the song arrangement screen. If gMusicSong is not set yet, it
 * becomes the song of the current record (address at
 * data_021cad24 + 0xB2C, song at +0x100). If the previous scene was 10,
 * the scene shows the song at gShopRecordSong instead (record
 * gSaveWorkBuffer) and sets otherSongShown. In that case, or if
 * target_021a2b75 is set, the scene goes to ARRANGE_HIGHLIGHTING with
 * prompt 0x16000C, and the first slot whose pattern is in use
 * (IsPatternInUse) is highlighted and selected.
 * With target_021a2b75 set, the selected slot's bar gets palette 1 and
 * bit 7 of its flags, a marker (widgetsC1FC[2]) moves to it, the search
 * skips that slot, and if no other slot is in use several controls are
 * hidden. */
extern "C" void EnterSongArrangementScene(ArrangementScene *scene)
{
    SceneManager *manager;
    MusicWidget *bar;
    s32 n, val, i, found;
    s16 h;

    if (target_021a2b75 == 0)
        gArrangementSelectedSlot = 0;
    target_021a2b6b = 0;
    scene->otherSongShown = 0;
    target_021a2c08 = 0;
    gArrangementOwnSong = 0;
    if (gMusicSong == 0) {
        u8 *record = *(u8 **)(gSaveManagerHigh + 0xb2c);
        target_021a2c20 = record;
        gMusicSong = (MusicSong *)(record + RECORD_SONG_OFFSET);
    }
    if (target_021a2b75 != 0) {
        scene->mode = ARRANGE_HIGHLIGHTING;
        gArrangementHighlightedSlot = 0;
        target_021a2c0c = gMusicEditTrack;
    }
    manager = (SceneManager *)scene->sceneManager;
    n = manager->count - 1;
    if (n >= 0)
        val = manager->history[n];
    else
        val = -1;
    if (val == SCENE_OTHER_SONG) {
        scene->mode = ARRANGE_HIGHLIGHTING;
        scene->otherSongShown = 1;
        gArrangementHighlightedSlot = 0;
        target_021a2b6a = 6;
        target_021a2b60 = 0;
        target_021a2c20 = gSaveWorkBuffer;
        gMusicSong = (MusicSong *)gShopRecordSong;
    }
    InitSongArrangementScene(scene);
    ResetArrangementPlaybackView(scene);
    SelectArrangementSlot(scene, 0, 1);
    UpdateSongLengthTimeDigits(scene);
    UpdateTempoIndexDigits(scene);
    SetArrangementMode(scene, ARRANGE_NORMAL);
    if (target_021a2b75 != 0 || scene->otherSongShown != 0) {
        SetArrangementMode(scene, ARRANGE_HIGHLIGHTING);
        DrawEditorPromptBackground(scene, scene->image24D8, GetMessageString(gMessageBank, 0x16000c));
        SeekKeyframeToEnd(scene->object0C84 + 0x24 /* its motion */);
        gArrangementHighlightedSlot = 0;
        for (i = 0; i < (u8)gMusicSong->pattern_slots; i++) {
            /* gMusicSong is re-read through a volatile access to match. */
            if (IsPatternInUse(*(MusicSong *volatile *)&gMusicSong, i) != 0) {
                gArrangementHighlightedSlot = i;
                break;
            }
        }
        SetEntryAnimation(&scene->widgets[gArrangementSelectedSlot], 0, 0);
        MoveArrangementPlaybackToSlot(scene, gArrangementHighlightedSlot);
        SelectArrangementSlot(scene, gArrangementHighlightedSlot, 1);
        SetControlVisibility(&scene->widgetsCE94[2], 0);
        SetControlVisibility(&scene->widgetsCE94[3], 0);
    }
    if (target_021a2b75 == 0)
        return;
    /* The bar is taken into a local twice, as the retail code does. */
    bar = &scene->widgets[ARRANGE_SLOT_WIDGETS + gArrangementSelectedSlot];
    bar->palette = 1;
    bar = &scene->widgets[ARRANGE_SLOT_WIDGETS + gArrangementSelectedSlot];
    bar->flags |= 0x80;
    SetControlVisibility(&scene->listC124, 1);
    SetControlVisibility(&scene->widgetsC1FC[0], 0);
    SetControlVisibility(&scene->widgetsC1FC[1], 0);
    h = gArrangementLayoutX[ARRANGE_SLOT_WIDGETS + gArrangementSelectedSlot].x;
    val = GetArrangementBarY(scene, gArrangementSelectedSlot);
    scene->widgetsC1FC[2].x = h;
    scene->widgetsC1FC[2].y = val;
    found = 0;
    gArrangementHighlightedSlot = 0;
    for (i = 0; i < (u8)gMusicSong->pattern_slots; i++) {
        if (i == gArrangementSelectedSlot)
            continue;
        if (IsPatternInUse(*(MusicSong *volatile *)&gMusicSong, i) != 0) {
            found = 1;
            gArrangementHighlightedSlot = i;
            break;
        }
    }
    SetEntryAnimation(&scene->widgets[0], 0, 0);
    SetEntryAnimation(&scene->widgets[gArrangementSelectedSlot], 0, 0);
    MoveArrangementPlaybackToSlot(scene, gArrangementHighlightedSlot);
    SelectArrangementSlot(scene, gArrangementHighlightedSlot, 1);
    if (found)
        return;
    SetControlVisibility(&scene->widgetsC724[0], 0);
    SetControlVisibility(&scene->widgetsCE94[10], 0);
    SetControlVisibility(&scene->widgets[ARRANGE_PLAYHEAD], 0);
    SetControlVisibility(&scene->widgetsCE94[8], 0);
    SetControlVisibility(&scene->widgetsCE94[9], 0);
    SetControlVisibility(&scene->widgets[ARRANGE_PLAYHEAD - 1], 0);
    SetEntryAnimation(&scene->widgets[gArrangementHighlightedSlot], 0, 0);
}
