/* ov018 021e2770: large scene setup routine (hand written from retail disassembly). */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitNoteEditorScene ov018_021e2770_usa_Function
#define AddDisplayChild target_02010eb0
#define SetControlVisibility target_0200ea20
#define LoadScreenTilemap target_02009380
#define gMusicEditTrack target_021a2c48
#define gMusicEditPatternIndex target_021a2bac
#define gBgLayers target_021a0ad0
#define gMusicEditTempo target_020c0b60
#define gMusicEditSong target_021a2c50
#define SetEntryAnimation target_02011960
#define PushShownMotionKeyframe target_0200d75c
#define ClearVramTile target_020085c0
#define gMusicEditOption target_021a2c40
#define SetSlideOutDown target_0200f53c
#define SetSlideOutRight target_0200f520
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define SetSlideInFromBottom target_0200f610
#define AttachSpriteWidgetToVector target_020114b0
#define SetSpriteAnimationIndex target_0200aa2c
#define gMusicEditGame target_021a2be8
#define gEditLock target_021a2c24
#define gScreens target_020c94f4
#define gPalettes target_021a0a6c
#define LoadMessageBank target_0200c2e0
#define SetTilemapFormatAndSize target_02008ddc
#define SetRomDirectory target_0200136c
#define LoadPaletteFileForTarget target_02007f08
#define LoadObjCharFile target_0200aff0
#define LoadCellBankFile target_0200b288
#define LoadAnimationBankFile target_0200b360
#define SetRadioChangeHandler target_02011dbc
#define SetMotionReverse target_0200ee2c
#define JumpObjectMotionToEnd target_0200e360
#define SetSlideInFromBottomLeft target_0200f640
#define GetMessageString target_0200c3cc
#define SlideHelpTextOut target_0203984c
#define FinishHelpTextSlide target_02039934
#define SelectRadioButton target_02011cc8
#define gMusicEditorMode target_020c0b57
#define gSaveManagerHigh target_021cad24
#define gNoteEditorCallbacks target_02207820
#define gMainBg1 target_021a0ae4
#define gSubBg1 target_021a0b34
#define gSound target_020ca010
#define gMusicEditorFolder target_0220a098
#define str_GTSEB_NCGR_P target_0220a0cc
#define str_GTSEB0_NCLR target_0220a0dc
#define str_GTSEO0_NCLR target_0220a0e8
#define str_GTSE2_NSCR target_0220a0f4
#define str_GTSEOB_NCGR_P target_0220a100
#define str_GTSEOT_NCGR_P target_0220a110
#define str_GTSEB_NCER_P target_0220a120
#define str_GTSEB_NANR_P target_0220a130
#define str_GTSET_NCER_P target_0220a140
#define str_GTSET_NANR_P target_0220a150
#define str_GTSE0_NSCR target_0220a160
#define str_GTSE1_NSCR target_0220a16c
#define str_GTSE3_NSCR target_0220a178
#define str_GTSETrack0_NSCR target_0220a184
#define str_GTSETrack1_NSCR target_0220a194
#define str_GTSEMask_NSCR target_0220a1a4
#define str_GTSETone0_NSCR target_0220a1b4
#define str_GTSETone1_NSCR target_0220a1c4
#define str_GTSEHumming0_NSCR target_0220a1d4
#define str_GTSEHumming1_NSCR target_0220a1e8
#define str_Menu_Misc_0220a1fc target_0220a1fc
#define str_MBaseWindow0_NSCR_ov018 target_0220a208
#define str_MBaseWindow1_NSCR_0220a21c target_0220a21c
#define str_MBaseWindow2_NSCR_0220a230 target_0220a230
#define InitNoteEditorScene_data_021fb318 target_021fb318
#define InitNoteEditorScene_data_021fb498 target_021fb498
#define InitNoteEditorScene_data_021fb198 target_021fb198
#define InitNoteEditorScene_data_021fc1f8 target_021fc1f8
#define InitNoteEditorScene_data_021fcf78 target_021fcf78
#define InitNoteEditorScene_data_021fb658 target_021fb658
#define InitNoteEditorScene_data_021fb218 target_021fb218
#define InitNoteEditorScene_data_021fb298 target_021fb298
#define InitNoteEditorScene_data_021fba78 target_021fba78
#define gKeyboardKeyShapes target_021fb13c
#define InitNoteEditorScene_data_021fb158 target_021fb158
#define ReleaseSoundEditorResources_021e47a4 target_021e47a4
#define InitializeScenePromptControls target_02035678
#define SaveUndoPattern target_021e973c
#define ResetScreenSettings target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define ResetBackgroundLayers target_02009b20
#define ResetAllBackgroundLayers target_02009bc8
#define LoadCharacterGraphicsFile target_020088e0
#define FillTilemapRange target_02008e20
#define LoadSceneExtendedPalettes target_02035b5c
#define SetSpriteAnimParams target_020118bc
#define AddRadioButton target_02011c68
#define SetDiagonalSlideOutMotion target_0200f558
#define MoveLeftThen target_0200f3b4
#define SetSlideOutUp target_0200f4f8
#define SetMusicWidgetPosition target_021dee60
#define SetUpInstrumentPicker target_021de834
#define InitCanvasSurface target_01ff82f0
#define FillCanvas target_01ff8398
#define SetTileLayer target_02016854
#define MapTileLayerToBg target_020169b0
#define UploadTileLayer target_02016860
#define InitializePromptTextLayers target_02038e58
#define ShowBarTextThenDefault target_02039814
#define ShowDefaultBarText target_02039548
#define IsEditedPatternLocked target_021ec084
#define SetSongGeneratorParams target_021f7fc0
#define InitTempoTiming target_020346e8
#define StartMicInput target_02018318
#define ResumeTutorialScript target_02046d6c
#define SetUpSceneBalloon target_02039d9c
#define HideMask target_02045e50
#define SetUpEventProcSprite target_02046ca8
#define ConfigureScoreWindow target_021ea214
#define CopySoundTrackIcon target_021dee6c
#define UploadDrumPreviewTiles target_021def24
#define DrawSpriteText_0203753c target_0203753c
#define LoadScoreBackgroundForTrack target_021ea350
#define RefreshScoreNoteSprites target_021ea7ec
#define RefreshReferenceNoteSprites target_021eaa44
#define RefreshPatternOverview target_021eac94
#define UpdateTrackSelectorSprite target_021eadfc
#define SetMusicSettingSpriteFrame107 target_021eae58
#define SetMusicSettingSpriteFrame10C target_021eaeac
#define PositionOverviewFrame target_021eaf00
#define UpdateNoteSelectionHighlight_021eaf3c target_021eaf3c
#define HideScoreControlsWhileBusy target_021eb444
#define UpdateTrackIndicatorSprite target_021eb0cc
#define StartDisplayFade target_02012198
#define LoadScreenSoundGroup target_0200604c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/music.h"

extern "C" {
extern MusicSong *gMusicEditSong;
extern u8 *gMusicEditGame; /* file buffer the default song lives in */
extern s32 target_021a2be4; /* pattern to copy the track from, or -1 */
extern s32 gMusicEditTrack;
extern s32 gMusicEditPatternIndex;
extern s32 gMusicEditOption;
extern s32 gEditLock;
extern s32 gMusicEditTempo;
extern u8 gMusicEditorMode;
extern s32 gNoCallback[2];
extern u8 gSaveManagerHigh[];
extern u8 gNoteEditorCallbacks[];
extern u8 gScreens[];
extern u8 gMessageBank[];
extern u8 gBgLayers[];
extern u8 gMainBg1[];
extern u8 target_021a0af8[];
extern u8 gSubBg1[];
extern u8 target_021a0b20[];
extern u8 gPalettes[];
extern u8 gSound[];
extern u8 gMusicEditorFolder[];
extern u8 str_GTSEB_NCGR_P[];
extern u8 str_GTSEB0_NCLR[];
extern u8 str_GTSEO0_NCLR[];
extern u8 str_GTSE2_NSCR[];
extern u8 str_GTSEOB_NCGR_P[];
extern u8 str_GTSEOT_NCGR_P[];
extern u8 str_GTSEB_NCER_P[];
extern u8 str_GTSEB_NANR_P[];
extern u8 str_GTSET_NCER_P[];
extern u8 str_GTSET_NANR_P[];
extern u8 str_GTSE0_NSCR[];
extern u8 str_GTSE1_NSCR[];
extern u8 str_GTSE3_NSCR[];
extern u8 str_GTSETrack0_NSCR[];
extern u8 str_GTSETrack1_NSCR[];
extern u8 str_GTSEMask_NSCR[];
extern u8 str_GTSETone0_NSCR[];
extern u8 str_GTSETone1_NSCR[];
extern u8 str_GTSEHumming0_NSCR[];
extern u8 str_GTSEHumming1_NSCR[];
extern u8 str_Menu_Misc_0220a1fc[];
extern u8 str_MBaseWindow0_NSCR_ov018[];
extern u8 str_MBaseWindow1_NSCR_0220a21c[];
extern u8 str_MBaseWindow2_NSCR_0220a230[];
extern u8 target_021fb398[];
extern u8 InitNoteEditorScene_data_021fb318[];
extern u8 target_02208798[];
extern u8 target_02208158[];
extern u8 target_02208258[];
extern u8 InitNoteEditorScene_data_021fb498[];
extern u8 InitNoteEditorScene_data_021fb198[];
extern u8 InitNoteEditorScene_data_021fc1f8[];
extern u8 InitNoteEditorScene_data_021fcf78[];
extern u8 InitNoteEditorScene_data_021fb658[];
extern u8 InitNoteEditorScene_data_021fb218[];
extern u8 InitNoteEditorScene_data_021fb298[];
extern u8 InitNoteEditorScene_data_021fba78[];
extern u8 gKeyboardKeyShapes[];
extern u8 target_02208398[];
extern u8 target_02208598[];
extern u8 InitNoteEditorScene_data_021fb158[];

s32 ReleaseSoundEditorResources_021e47a4(...);
s32 InitializeScenePromptControls(...);
s32 LoadMessageBank(...);
s32 SaveUndoPattern(...);
s32 ResetScreenSettings(...);
s32 ApplyDisplaySettings(...);
s32 ResetBackgroundLayers(...);
s32 SetTilemapFormatAndSize(...);
s32 ResetAllBackgroundLayers(...);
s32 SetRomDirectory(...);
s32 LoadCharacterGraphicsFile(...);
s32 LoadPaletteFileForTarget(...);
s32 LoadScreenTilemap(...);
s32 LoadObjCharFile(...);
s32 LoadCellBankFile(...);
s32 LoadAnimationBankFile(...);
s32 FillTilemapRange(...);
s32 LoadSceneExtendedPalettes(...);
s32 SetSpriteAnimParams(...);
s32 SetSlideOutDown(...);
s32 AddRadioButton(...);
s32 SetRadioChangeHandler(...);
s32 SetMotionReverse(...);
s32 JumpObjectMotionToEnd(...);
s32 SetSlideInFromBottom(...);
s32 AddDisplayChild(...);
s32 SetSlideOutRight(...);
s32 SetSlideInFromBottomLeft(...);
s32 SetDiagonalSlideOutMotion(...);
s32 SetControlVisibility(...);
s32 SetEntryAnimation(...);
s32 PushShownMotionKeyframe(...);
s32 AttachSpriteWidgetToVector(...);
s32 MoveLeftThen(...);
s32 SetSlideOutUp(...);
s32 SetMusicWidgetPosition(...);
s32 SetSpriteAnimationIndex(...);
s32 SetUpInstrumentPicker(...);
s32 InitCanvasSurface(...);
s32 FillCanvas(...);
s32 SetTileLayer(...);
s32 MapTileLayerToBg(...);
s32 UploadTileLayer(...);
s32 GetMessageString(...);
s32 InitializePromptTextLayers(...);
s32 ShowBarTextThenDefault(...);
s32 ShowDefaultBarText(...);
s32 SlideHelpTextOut(...);
s32 FinishHelpTextSlide(...);
s32 IsEditedPatternLocked(...);
s32 SetSongGeneratorParams(...);
s32 InitTempoTiming(...);
s32 StartMicInput(...);
s32 ResumeTutorialScript(...);
s32 SetUpSceneBalloon(...);
s32 HideMask(...);
s32 SetUpEventProcSprite(...);
s32 ClearVramTile(...);
s32 ConfigureScoreWindow(...);
s32 SelectRadioButton(...);
s32 CopySoundTrackIcon(...);
s32 UploadDrumPreviewTiles(...);
s32 DrawSpriteText_0203753c(...);
s32 LoadScoreBackgroundForTrack(...);
s32 RefreshScoreNoteSprites(...);
s32 RefreshReferenceNoteSprites(...);
s32 RefreshPatternOverview(...);
s32 UpdateTrackSelectorSprite(...);
s32 SetMusicSettingSpriteFrame107(...);
s32 SetMusicSettingSpriteFrame10C(...);
s32 PositionOverviewFrame(...);
s32 UpdateNoteSelectionHighlight_021eaf3c(...);
s32 HideScoreControlsWhileBusy(...);
s32 UpdateTrackIndicatorSprite(...);
s32 StartDisplayFade(...);
s32 LoadScreenSoundGroup(...);
}

typedef void (*VFunc)(u8 *, u8 *, u8 *);

#define W(o) (*(s32 *)(editor + (o)))
#define WP(o) (*(u8 **)(editor + (o)))
#define H(o) (*(s16 *)(editor + (o)))
#define B(o) (*(u8 *)(editor + (o)))
#define GW(o) (*(s32 *)(gNoteEditorCallbacks + (o)))
#define CAST(x) ((x) != 0 ? (x) + 0x38 : (u8 *)0)
#define INIT(o) SetSpriteAnimParams((o), W(0x24d0), W(0x24d4), 0)
#define VCALL(o, t) ((VFunc)(*(u8 ***)(o))[0x38 / 4])((o), (t), CAST(editor))
/* Byte `offset` of pattern `index` of gMusicEditSong, addressed from the
 * start of the song (offsets include MUSIC_SONG_PATTERNS_OFFSET). The retail
 * code computes the addresses in this order; the member forms
 * (gMusicEditSong->patterns[index].notes[track][step]) compile differently. */
#define PATTERN_BYTE(index, offset) (((u8 *)gMusicEditSong + (index) * sizeof(MusicPattern))[offset])
#define NOTE_OFFSET(track, step) ((track) * MUSIC_STEPS + (step) + MUSIC_SONG_PATTERNS_OFFSET)
#define DRUM_OFFSET(row, step)     ((row) * MUSIC_STEPS + (step) + MUSIC_SONG_PATTERNS_OFFSET + MUSIC_PATTERN_DRUMS_OFFSET)
#define TRACK_OFFSET(field, track) ((track) + MUSIC_SONG_PATTERNS_OFFSET + (field))

/* Loop: init, virtual setup from table, append to list (02010eb0). */
#define LOOP_ADD(base, stride, n, tbl, list)                                  \
    for (i = 0; i < (n); i++) {                                               \
        u8 *o = editor + (base) + i * (stride);                                    \
        INIT(o);                                                              \
        VCALL(o, (tbl) + i * 64);                                             \
        AddDisplayChild(editor + (list), o);                                       \
    }

/* Same, clearing bit 0x20 of byte 0x20 before appending. */
#define LOOP_ADD_CLR(base, stride, n, tbl, list)                              \
    for (i = 0; i < (n); i++) {                                               \
        u8 *o = editor + (base) + i * (stride);                                    \
        INIT(o);                                                              \
        VCALL(o, (tbl) + i * 64);                                             \
        o[0x20] &= ~0x20;                                                     \
        AddDisplayChild(editor + (list), o);                                       \
    }

/* Loop of 0x174-sized items added with 02011c68. */
#define LOOP_C68(base, n, tbl, list, extra)                                   \
    for (i = 0; i < (n); i++) {                                               \
        u8 *o = editor + (base) + i * 0x174;                                       \
        INIT(o);                                                              \
        VCALL(o, (tbl) + i * 64);                                             \
        extra;                                                                \
        AddRadioButton(editor + (list), o, 1, 0, 0);                              \
    }

/* Sets up the pattern editor scene: loads its messages, graphics and
 * widgets, timing (from the song's option and tempo globals), microphone
 * sampler and script controls, then draws the score. When target_021a2be4
 * is a pattern index, the current track's notes (all four drum rows for the
 * rhythm track), volume, pan and instrument are first copied from that
 * pattern into the pattern being edited. */
extern "C" void InitNoteEditorScene(u8 *editor)
{
    s32 i;
    s32 j;

    ReleaseSoundEditorResources_021e47a4(editor);
    InitializeScenePromptControls(editor);
    LoadMessageBank(gMessageBank, 0x12);
    LoadMessageBank(gMessageBank, 0x13);
    if (gMusicEditSong == 0) {
        /* Default: song + 7 is +0xB961 of the buffer, where a microgame
         * file keeps its one pattern (docs/diy_music_format.md). */
        u8 *v = *(u8 **)(gSaveManagerHigh + 0xb2c);
        gMusicEditGame = v;
        gMusicEditSong = (MusicSong *)(v + 0xb95a);
    }
    if (target_021a2be4 >= 0) {
        SaveUndoPattern(editor);
        if (gMusicEditTrack != 4) {
            for (i = 0; i < 0x20; i++) {
                PATTERN_BYTE(gMusicEditPatternIndex, NOTE_OFFSET(gMusicEditTrack, i)) =
                    PATTERN_BYTE(target_021a2be4, NOTE_OFFSET(gMusicEditTrack, i));
            }
        } else {
            for (j = 0; j < 4; j++) {
                for (i = 0; i < 0x20; i++) {
                    PATTERN_BYTE(gMusicEditPatternIndex, DRUM_OFFSET(j, i)) =
                        PATTERN_BYTE(target_021a2be4, DRUM_OFFSET(j, i));
                }
            }
        }
        PATTERN_BYTE(gMusicEditPatternIndex, TRACK_OFFSET(MUSIC_PATTERN_VOLUME_OFFSET, gMusicEditTrack)) =
            PATTERN_BYTE(target_021a2be4, TRACK_OFFSET(MUSIC_PATTERN_VOLUME_OFFSET, gMusicEditTrack));
        PATTERN_BYTE(gMusicEditPatternIndex, TRACK_OFFSET(MUSIC_PATTERN_PAN_OFFSET, gMusicEditTrack)) =
            PATTERN_BYTE(target_021a2be4, TRACK_OFFSET(MUSIC_PATTERN_PAN_OFFSET, gMusicEditTrack));
        PATTERN_BYTE(gMusicEditPatternIndex, TRACK_OFFSET(MUSIC_PATTERN_INSTRUMENT_OFFSET, gMusicEditTrack)) =
            PATTERN_BYTE(target_021a2be4, TRACK_OFFSET(MUSIC_PATTERN_INSTRUMENT_OFFSET, gMusicEditTrack));
    }

    {
        u8 *q = gScreens;
        ResetScreenSettings(q);
        *(s32 *)(q + 0x4) = 3;
        *(s32 *)(q + 0x138) = 0x17;
        *(s32 *)(q + 0x34) = 1;
        *(s32 *)(q + 0x60) = 5;
        *(s32 *)(q + 0x158) = 3;
        *(s32 *)(q + 0x170) = 3;
        *(s32 *)(q + 0x64) = 1;
        *(s32 *)(q + 0x6c) = 3;
        *(s32 *)(q + 0x70) = 0;
        *(s32 *)(q + 0x244) = 0xf;
        B(0x2b768) = 0;
        *(s32 *)(q + 0x124) = *(s8 *)(editor + 0x2b768);
        *(s32 *)(q + 0x128) = 0x10 - *(s8 *)(editor + 0x2b768);
        *(s32 *)(q + 0x254) = *(s8 *)(editor + 0x2b768);
        ApplyDisplaySettings(q);
    }

    ResetBackgroundLayers(gBgLayers);
    SetTilemapFormatAndSize(target_021a0af8, 3, 0);
    SetTilemapFormatAndSize(gSubBg1, 1, 0);
    ResetAllBackgroundLayers(gBgLayers);
    SetRomDirectory(gMusicEditorFolder);
    LoadCharacterGraphicsFile(0x34, str_GTSEB_NCGR_P, 0, 1);
    LoadPaletteFileForTarget(gPalettes, 0x34, str_GTSEB0_NCLR, 0);
    LoadPaletteFileForTarget(gPalettes, 0x38, str_GTSEO0_NCLR, 0);
    LoadScreenTilemap(target_021a0b20, str_GTSE2_NSCR, 0, 0);
    LoadObjCharFile(0x10, str_GTSEOB_NCGR_P, 0, 1);
    LoadObjCharFile(0x20, str_GTSEOT_NCGR_P, 0, 1);
    W(0x24c8) = LoadCellBankFile(editor + 0x24d0, str_GTSEB_NCER_P, 1);
    W(0x24cc) = LoadAnimationBankFile(editor + 0x24d4, str_GTSEB_NANR_P, 1);
    W(0x24d8) = LoadCellBankFile(editor + 0x24e0, str_GTSET_NCER_P, 1);
    W(0x24dc) = LoadAnimationBankFile(editor + 0x24e4, str_GTSET_NANR_P, 1);
    gBgLayers[0x10] = 1;
    gBgLayers[0x24] = 1;
    gBgLayers[0x38] = 1;
    gBgLayers[0x60] = 1;
    gBgLayers[0x74] = 1;
    gBgLayers[0x88] = 1;
    FillTilemapRange(gMainBg1, 0);
    LoadScreenTilemap(editor + 0x2524, str_GTSE0_NSCR, 0, 0);
    LoadScreenTilemap(editor + 0x2538, str_GTSE1_NSCR, 0, 0);
    LoadScreenTilemap(editor + 0x254c, str_GTSE3_NSCR, 0, 0);
    LoadScreenTilemap(editor + 0x2560, str_GTSETrack0_NSCR, 0, 0);
    LoadScreenTilemap(editor + 0x2574, str_GTSETrack1_NSCR, 0, 0);
    LoadScreenTilemap(editor + 0x2588, str_GTSEMask_NSCR, 0, 0);
    LoadScreenTilemap(editor + 0x259c, str_GTSETone0_NSCR, 0, 0);
    LoadScreenTilemap(editor + 0x25b0, str_GTSETone1_NSCR, 0, 0);
    LoadScreenTilemap(editor + 0x25c4, str_GTSEHumming0_NSCR, 0, 0);
    LoadScreenTilemap(editor + 0x25d8, str_GTSEHumming1_NSCR, 0, 0);
    SetRomDirectory(str_Menu_Misc_0220a1fc);
    LoadScreenTilemap(editor + 0x24e8, str_MBaseWindow0_NSCR_ov018, 0, 0);
    LoadScreenTilemap(editor + 0x24fc, str_MBaseWindow1_NSCR_0220a21c, 0, 0);
    LoadScreenTilemap(editor + 0x2510, str_MBaseWindow2_NSCR_0220a230, 0, 0);
    LoadSceneExtendedPalettes();

    LOOP_C68(0x26d4, 4, target_021fb398, 0x25ec, SetSlideOutDown(o, 0x20));
    SetRadioChangeHandler(editor + 0x25ec, CAST(editor), GW(0x268), GW(0x26c) - 0x70);
    SetSlideOutDown(editor + 0x25ec, 0x20);
    SetMotionReverse(editor + 0x2b30, gMusicEditTrack != 4);
    JumpObjectMotionToEnd(editor + 0x2b30);

    LOOP_C68(0x2d8c, 2, InitNoteEditorScene_data_021fb318, 0x2ca4, (void)0);
    SetRadioChangeHandler(editor + 0x2ca4, CAST(editor), GW(0x260), GW(0x264) - 0x70);
    SetSlideInFromBottom(editor + 0x2ca4, 0x20);
    SetSlideOutDown(editor + 0x2d8c, 0x20);
    SetSlideOutDown(editor + 0x2f00, 0x20);

    LOOP_ADD(0x314c, 0x170, 0xd, target_02208798, 0x3074);
    SetSlideOutRight(editor + 0x359c, 0x30);
    SetSlideOutRight(editor + 0x387c, 0x30);
    SetSlideOutRight(editor + 0x370c, 0x30);
    SetSlideInFromBottomLeft(editor + 0x314c, 0x20);
    SetDiagonalSlideOutMotion(editor + 0x32bc, 0x20);
    SetSlideInFromBottomLeft(editor + 0x342c, 0x20);
    SetSlideOutRight(editor + 0x39ec, 0x30);
    SetSlideOutRight(editor + 0x3ccc, 0x30);
    SetSlideInFromBottom(editor + 0x3fac, 0x20);
    SetSlideInFromBottom(editor + 0x411c, 0x20);
    SetSlideInFromBottom(editor + 0x428c, 0x20);
    SetSlideOutDown(editor + 0x3b5c, 0x20);
    SetControlVisibility(editor + 0x39ec, gMusicEditTempo == -1);
    SetControlVisibility(editor + 0x3b5c, gMusicEditTempo != -1);

    LOOP_ADD(0x44d4, 0x170, 4, target_02208158, 0x43fc);
    SetEntryAnimation(editor + 0x47b4, gMusicEditorMode == 0, 0);

    LOOP_ADD(0x4b6c, 0x170, 5, target_02208258, 0x4a94);
    W(0x4bf8) = GW(0x258);
    W(0x4bfc) = GW(0x25c) - 0x70;
    W(0x4c00) = GW(0x250);
    W(0x4c04) = GW(0x254) - 0x70;
    B(0x4b8c) |= 0x80;
    SetControlVisibility(editor + 0x4cdc, 0);
    {
        s16 y = (s16)(0x46 - W(0x2b774) * 13);
        u8 *o4 = editor + 0x4b6c;
        u8 *o5 = editor + 0x4e4c;
        u8 *o6 = editor + 0x4cdc;
        o4[0x2c] |= 1;
        o5[0x2c] |= 1;
        o6[0x2c] |= 1;
        PushShownMotionKeyframe(o4 + 0x24, 0, -1, 0, 0, 4);
        PushShownMotionKeyframe(o4 + 0x24, 8, -1, 0, (s32)y, 0);
        PushShownMotionKeyframe(o5 + 0x24, 0, -1, 0, 0, 4);
        PushShownMotionKeyframe(o5 + 0x24, 8, -1, 0, (s32)y, 0);
        PushShownMotionKeyframe(o6 + 0x24, 0, -1, 0, 0, 4);
        PushShownMotionKeyframe(o6 + 0x24, 8, -1, 0, (s32)y, 0);
    }

    AttachSpriteWidgetToVector(editor + 0x529c, editor + 0x5374, InitNoteEditorScene_data_021fb498, 7, CAST(editor), W(0x24e0), W(0x24e4), 0);
    B(0x52bc) &= ~0x20;
    SetEntryAnimation(editor + 0x57c4, 0, gEditLock);
    SetControlVisibility(editor + 0x5934, gMusicEditTempo != -1);
    SetControlVisibility(editor + 0x5aa4, gMusicEditOption == 1);
    SetControlVisibility(editor + 0x5c14, gMusicEditTempo != -1);
    if (gMusicEditPatternIndex != -1)
        SetEntryAnimation(editor + 0x5934, 0, gMusicEditPatternIndex);
    if (gMusicEditOption != -1)
        SetEntryAnimation(editor + 0x5aa4, 0, gMusicEditOption);
    if (gMusicEditTempo != -1)
        SetEntryAnimation(editor + 0x5c14, 0, gMusicEditTempo);

    AttachSpriteWidgetToVector(editor + 0x5d84, editor + 0x5e5c, InitNoteEditorScene_data_021fb198, 2, CAST(editor), W(0x24d0), W(0x24d4), 0);
    B(0x5da4) |= 0x80;
    SetControlVisibility(editor + 0x5e5c, 0);
    AttachSpriteWidgetToVector(editor + 0x613c, editor + 0x6214, InitNoteEditorScene_data_021fc1f8, 0x36, CAST(editor), W(0x24e0), W(0x24e4), 0);
    B(0x615c) |= 0x80;
    SetControlVisibility(editor + 0x6664, 0);
    SetControlVisibility(editor + 0xa884, 1);
    H(0x63be) = (s16)(gMusicEditTrack * 0x18);
    SetEntryAnimation(editor + 0x64f4, 0, gMusicEditOption == 1 ? 3 : 0);
    B(0x615c) &= ~0x20;
    B(0x5da4) &= ~0x20;
    MoveLeftThen(editor + 0xae44, 0x20, 8, CAST(editor), gNoCallback[0], gNoCallback[1]);

    LOOP_ADD_CLR(0xb08c, 0x170, 0x80, InitNoteEditorScene_data_021fcf78, 0xafb4);
    LOOP_ADD_CLR(0x16964, 0x170, 8, InitNoteEditorScene_data_021fb658, 0x1688c);
    SetSlideOutUp(editor + 0x1688c, 0x20);
    AddDisplayChild(editor + 0xafb4, editor + 0x1688c);
    B(0xafd4) |= 0x80;
    H(0xafc8) = (s16)(0x78 - W(0x2b74c) * 12);
    H(0xafca) = 0x54;
    B(0xafd4) &= ~0x20;

    for (i = 0; i < 0x20; i++) {
        u8 *o = editor + 0x175bc + i * 0x170;
        INIT(o);
        H(i * 0x170 + 0x175d0) = H(i * 0x170 + 0xb0a0);
        o[0x20] &= ~0x10;
        o[0x20] &= ~0x20;
        AddDisplayChild(editor + 0x174e4, o);
    }
    SetControlVisibility(editor + 0x174e4, 0);
    H(0x174f8) = (s16)(0x78 - W(0x2b74c) * 12);
    H(0x174fa) = 0x54;

    LOOP_ADD(0x1a494, 0x170, 2, InitNoteEditorScene_data_021fb218, 0x1a3bc);
    SetControlVisibility(editor + 0x1a3bc, 0);
    LOOP_ADD(0x1a84c, 0x170, 2, InitNoteEditorScene_data_021fb298, 0x1a774);
    SetControlVisibility(editor + 0x1a774, 0);
    LOOP_ADD(0x1ac04, 0x170, 10, InitNoteEditorScene_data_021fba78, 0x1ab2c);
    SetControlVisibility(editor + 0x1ab2c, 0);

    H(0x21c20) = 0x78;
    H(0x21c22) = 0x54;
    H(0x21c26) = 0x60;
    H(0x21c28) = 0x4c;
    WP(0x21c64) = CAST(editor);
    W(0x21c78) = GW(0x248);
    W(0x21c7c) = GW(0x24c) - 0x70;
    W(0x21c90) = GW(0x240);
    W(0x21c94) = GW(0x244) - 0x70;
    W(0x21c80) = GW(0x238);
    W(0x21c84) = GW(0x23c) - 0x70;
    W(0x21c98) = GW(0x230);
    W(0x21c9c) = GW(0x234) - 0x70;
    W(0x21ca0) = GW(0x228);
    W(0x21ca4) = GW(0x22c) - 0x70;
    W(0x21c88) = GW(0x220);
    W(0x21c8c) = GW(0x224) - 0x70;
    B(0x21c2d) |= 8;
    H(0x21ce8) = 0x10;
    H(0x21cea) = 0x54;
    H(0x21cee) = 8;
    H(0x21cf0) = 0x4c;
    WP(0x21d2c) = CAST(editor);
    W(0x21d40) = GW(0x218);
    W(0x21d44) = GW(0x21c) - 0x70;
    W(0x21d58) = GW(0x210);
    W(0x21d5c) = GW(0x214) - 0x70;
    W(0x21d48) = GW(0x440);
    W(0x21d4c) = GW(0x444) - 0x70;
    W(0x21d60) = GW(0x430);
    W(0x21d64) = GW(0x434) - 0x70;
    B(0x21cf5) |= 8;

    for (i = 0; i < 0x19; i++) {
        u8 *o = editor + 0x1d034 + i * 0x170;
        u8 k;
        INIT(o);
        k = gKeyboardKeyShapes[i];
        SetMusicWidgetPosition(o, (s32)(s16)(k >= 3 ? -4 : 0), (s32)(s16)(0x48 - i * 6));
        SetSpriteAnimationIndex(o + 0xc8, (s32)(s16)(k * 2 + 0xf8));
        AddDisplayChild(editor + 0x1cf5c, o);
    }
    H(0x1cf70) = 0x10;
    H(0x1cf72) = 0x54;
    SetControlVisibility(editor + 0x1cf5c, 1);
    B(0x1cf7c) |= 0x80;

    for (i = 0; i < 10; i++) {
        u8 *o = editor + 0x1f4fc + i * 0x170;
        INIT(o);
        AddDisplayChild(editor + 0x1f424, o);
    }
    SetControlVisibility(editor + 0x1f424, 0);

    for (i = 0; i < 0xe; i++) {
        u8 *o = editor + 0x1bb3c + i * 0x170;
        INIT(o);
        H(i * 0x170 + 0x1bb50) = 0;
        H(i * 0x170 + 0x1bb52) = (s16)(0x48 - i * 11);
        SetSpriteAnimationIndex(o + 0xc8, (s32)(s16)(i + 0x53));
        AddDisplayChild(editor + 0x1ba64, o);
    }
    H(0x1ba78) = 0x10;
    H(0x1ba7a) = 0x54;
    SetControlVisibility(editor + 0x1ba64, 0);
    B(0x1ba84) |= 0x80;

    LOOP_ADD(0x20434, 0x170, 8, target_02208398, 0x2035c);
    for (i = 2; i <= 6; i++)
        B(i * 0x170 + 0x204f0) = (u8)(i - 2);
    SetControlVisibility(editor + 0x2035c, 0);

    LOOP_ADD(0x2108c, 0x170, 8, target_02208598, 0x20fb4);
    for (i = 2; i <= 6; i++)
        B(i * 0x170 + 0x21148) = (u8)(i - 2);
    SetControlVisibility(editor + 0x20fb4, 0);

    W(0x21258) = GW(0xe8);
    W(0x2125c) = GW(0xec) - 0x70;
    INIT(editor + 0x21d9c);
    B(0x21dbc) |= 0x80;
    SetControlVisibility(editor + 0x21d9c, 0);
    INIT(editor + 0x2207c);
    SetControlVisibility(editor + 0x2207c, 0);
    WP(0x220d4) = CAST(editor);
    H(0x221e8) = 0x38;
    W(0x22120) = GW(0x1f8);
    W(0x22124) = GW(0x1fc) - 0x70;

    for (j = 0; j < 2; j++) {
        for (i = 0; i < 3; i++) {
            u8 *o = editor + 0x221ec + j * 0x4a4 + i * 0x18c;
            INIT(o);
            SetSpriteAnimationIndex(o + 0xc8, (s32)(s16)(i + 0x3b));
            o[0xdf] |= 1;
            if (j == 1)
                *(u16 *)(o + 0x164) |= 0xc00;
            AddDisplayChild(editor + 0x1ab2c, o);
        }
    }

    WP(0x22b8c) = CAST(editor);
    B(0x22b55) |= 1;
    SetUpInstrumentPicker(editor + 0x234b4, W(0x24d0), W(0x24d4), 0, 0x41);
    WP(0x2350c) = CAST(editor);
    W(0x2b730) = GW(0x1f0);
    W(0x2b734) = GW(0x1f4) - 0x70;
    W(0x2b738) = GW(0x1e8);
    W(0x2b73c) = GW(0x1ec) - 0x70;
    WP(0x2b71c) = (u8 *)gMusicEditSong;
    W(0x2b720) = gMusicEditPatternIndex;
    W(0x2b724) = gMusicEditTrack;
    H(0x2be8c) = 1;
    InitCanvasSurface(editor + 0x2be78, 0x18, 0x13);
    FillCanvas(editor + 0x2be78, 0);
    SetTileLayer(editor + 0x2be6c, editor + 0x2be78, 0x17, 2);
    MapTileLayerToBg(editor + 0x2be6c, 3, 1, 0, 1, 0, 0);
    UploadTileLayer(editor + 0x2be6c);
    InitializePromptTextLayers(editor, GetMessageString(gMessageBank, 0x13006e), 1, 1);
    if (gEditLock != 3) {
        ShowBarTextThenDefault(editor, GetMessageString(gMessageBank, 0x13006b));
    } else {
        ShowDefaultBarText(editor);
        SlideHelpTextOut(editor);
        FinishHelpTextSlide(editor);
        SetControlVisibility(editor + 0xacd4, 0);
        SetMotionReverse(editor + 0xae44, 0);
        JumpObjectMotionToEnd(editor + 0xae44);
    }
    if (IsEditedPatternLocked(editor) != 0) {
        SlideHelpTextOut(editor);
        FinishHelpTextSlide(editor);
    }
    SetSongGeneratorParams(editor + 0x2cfb4, W(0x24d0), W(0x24d4), 0, 0x13e);
    W(0x304a0) = GW(0xd8);
    W(0x304a4) = GW(0xdc) - 0x70;
    W(0x304a8) = GW(0x1d0);
    W(0x304ac) = GW(0x1d4) - 0x70;
    W(0x304b0) = GW(0x1d8);
    W(0x304b4) = GW(0x1dc) - 0x70;
    W(0x304b8) = GW(0x1c8);
    W(0x304bc) = GW(0x1cc) - 0x70;
    InitTempoTiming(editor + 0x2be4c, 0);
    {
        s32 v = gMusicEditOption;
        if (v == -1)
            v = 0;
        W(0x2be50) = v;
        v = gMusicEditTempo;
        W(0x2be54) = (v != -1) ? v * 10 + 0x3c : 0x78;
    }
    StartMicInput(editor + 0x2bf78);

    AddDisplayChild(editor + 0x38, editor + 0x529c);
    AddDisplayChild(editor + 0x38, editor + 0x5d84);
    AddDisplayChild(editor + 0x38, editor + 0x613c);
    AddDisplayChild(editor + 0x38, editor + 0x21c0c);
    AddDisplayChild(editor + 0x38, editor + 0x25ec);
    AddDisplayChild(editor + 0x38, editor + 0x2ca4);
    AddDisplayChild(editor + 0x38, editor + 0x3074);
    AddDisplayChild(editor + 0x38, editor + 0x174e4);
    AddDisplayChild(editor + 0x38, editor + 0xafb4);
    AddDisplayChild(editor + 0x38, editor + 0x4a94);
    AddDisplayChild(editor + 0x38, editor + 0x21cd4);
    AddDisplayChild(editor + 0x38, editor + 0x1ba64);
    AddDisplayChild(editor + 0x38, editor + 0x1cf5c);
    AddDisplayChild(editor + 0x38, editor + 0x1f424);
    AddDisplayChild(editor + 0x38, editor + 0x21d9c);
    AddDisplayChild(editor + 0x38, editor + 0x19c);
    AddDisplayChild(editor + 0x38, editor + 0x43fc);
    AddDisplayChild(editor + 0x38, editor + 0x234b4);
    AddDisplayChild(editor + 0x38, editor + 0x2035c);
    AddDisplayChild(editor + 0x38, editor + 0x20fb4);
    AddDisplayChild(editor + 0x38, editor + 0x2cfb4);
    AddDisplayChild(editor + 0x38, editor + 0x1a3bc);
    AddDisplayChild(editor + 0x38, editor + 0x1a774);
    AddDisplayChild(editor + 0x38, editor + 0x1ab2c);
    AddDisplayChild(editor + 0x38, editor + 0x2207c);
    AddDisplayChild(editor + 0x38, editor + 0x23000);
    AddDisplayChild(editor + 0x38, editor + 0xedc);
    AddDisplayChild(editor + 0x38, editor + 0x22c10);
    AddDisplayChild(editor + 0x38, editor + 0x22b34);
    AddDisplayChild(editor + 0x38, editor + 0x23170);

    if (ResumeTutorialScript(editor + 0x23170) != 0) {
        u8 *o = editor + 0x23000;
        SetUpSceneBalloon(editor);
        HideMask(editor + 0x22c10);
        WP(0x22c68) = CAST(editor);
        INIT(o);
        VCALL(o, InitNoteEditorScene_data_021fb158);
        SetControlVisibility(o, 0);
        B(0x23018) = 1;
        SetUpEventProcSprite(editor + 0x23170, W(0x24d0), W(0x24d4), 0, 0x3e);
        WP(0x231c8) = CAST(editor);
        WP(0x23288) = editor + 0x22b34;
        WP(0x2328c) = editor + 0xedc;
        WP(0x23290) = editor + 0x23000;
        WP(0x23294) = editor + 0x22c10;
        WP(0x23284) = editor + 0x19c;
        WP(0x23280) = editor + 0x24fc;
        H(0x23248) = 0x300;
        W(0x23450) = GW(0x3a8);
        W(0x23454) = GW(0x3ac) - 0x70;
    }

    ClearVramTile(0x14, 0);
    ClearVramTile(0x15, 0);
    ClearVramTile(0x16, 0);
    ClearVramTile(0x17, 0);
    ClearVramTile(0x17, 1);
    ClearVramTile(0x24, 0);
    ConfigureScoreWindow(editor);
    {
        u8 *q = gScreens;
        *(s32 *)(q + 0x1fc) = 0;
        *(s32 *)(q + 0x200) = 0;
        *(s32 *)(q + 0x204) = 0;
        *(s32 *)(q + 0x208) = 0;
        *(s32 *)(q + 0x20c) = 0;
        *(s32 *)(q + 0x210) = 0;
        *(s32 *)(q + 0x214) = 0;
        *(s32 *)(q + 0x218) = 0;
        *(s32 *)(q + 0x21c) = 0x1f;
        q[0x220] = 0;
        *(s32 *)(q + 0x234) = 0x1f;
        q[0x238] = 0;
        *(s32 *)(q + 0x224) = 0x1f;
        q[0x228] = 1;
        *(s32 *)(q + 0x23c) = 3;
        *(s32 *)(q + 0x240) = 2;
    }
    SelectRadioButton(editor + 0x25ec, 0);
    SelectRadioButton(editor + 0x2ca4, 0);
    W(0x2b720) = gMusicEditPatternIndex;
    W(0x2b724) = gMusicEditTrack;
    CopySoundTrackIcon(editor + 0x234b4, editor + 0x359c);
    UploadDrumPreviewTiles(editor + 0x234b4);
    {
        u8 *b = gMusicEditGame;
        b[0x34] = 0;
        DrawSpriteText_0203753c(editor + 0x5654, b + 0x1c);
    }
    LoadScoreBackgroundForTrack(editor);
    RefreshScoreNoteSprites(editor);
    RefreshReferenceNoteSprites(editor);
    RefreshPatternOverview(editor);
    UpdateTrackSelectorSprite(editor);
    SetMusicSettingSpriteFrame107(editor, 0);
    SetMusicSettingSpriteFrame10C(editor, 0);
    PositionOverviewFrame(editor);
    UpdateNoteSelectionHighlight_021eaf3c(editor);
    HideScoreControlsWhileBusy(editor);
    UpdateTrackIndicatorSprite(editor);
    StartDisplayFade(editor + 0x22b34, 1, 0x10, 1, 1);
    W(0x22be8) = gNoCallback[0];
    W(0x22bec) = gNoCallback[1];
    LoadScreenSoundGroup(gSound, 0x1d);
}
