/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSoundEditorControl_021e77e4 ov018_021e77e4_usa_point_update
#define NNS_SndPlayerStopSeqByPlayerNo target_0208c240
#define ShowControlWithParams target_02012198
#define PlaySoundEffect target_02005ba4
#define StopSoundHandle_02005be0 target_02005be0
#define SetSpriteAnimationIndex target_0200aa2c
#define SetAnimationIfChanged target_0200aa6c
#define SetControlVisibility target_0200ea20
#define SetWidgetPositionY target_0200f610
#define SetWidgetTextFromTable target_02037c78
#define AnimatePromptTextFromTable target_02037cf8
#define _s32_div_f target_020b3f68
#define DynamicCast target_020b6384
#define ClampInt_021de4e0 target_021de4e0
#define CopySoundTrackIcon target_021dee6c
#define UploadDrumPreviewTiles target_021def24
#define StartPanelScrollTracks target_021e01e4
#define CopyTrackRowToScene2B9A9 target_021e977c
#define CopyTrackSettingsFromEditorAlt target_021e97b8
#define CopyTrackRowToScene2BABD target_021e97f8
#define PlaySoundEditorOpenCloseSound target_021e9834
#define CopySceneTrackRowToSave target_021e98dc
#define CopySelectedNotes target_021e9c48
#define PasteSelectedNotes target_021e9dac
#define ShowTrackSelectionControls target_021ea1b8
#define DrawScoreGridTiles target_021ea40c
#define RefreshScoreNoteSprites target_021ea7ec
#define SetMusicSettingSpriteFrame107 target_021eae58
#define SetMusicSettingSpriteFrame10C target_021eaeac
#define SetMusicCursorPosition target_021eaf00
#define UpdateNoteSelectionHighlight_021eaf3c target_021eaf3c
#define UpdatePlayheadSprites target_021eb160
#define PositionSoundPanelWidget target_021eb3a4
#define UpdateSoundPanelSelectionFlag target_021eb4fc
#define RemoveDuplicateDrumNotes target_021eb550
#define ResetTrackPan target_021ebd6c
#define IsSoundSlotEnabled target_021ec084
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_02207820;
extern s32 PlaySoundEffect();
extern s32 StopSoundHandle_02005be0();
extern s32 SetSpriteAnimationIndex();
extern s32 SetAnimationIfChanged();
extern s32 SetControlVisibility();
extern s32 SetWidgetPositionY();
extern s32 ShowControlWithParams();
extern s32 SetWidgetTextFromTable();
extern s32 AnimatePromptTextFromTable();
extern s32 NNS_SndPlayerStopSeqByPlayerNo();
extern s32 _s32_div_f();
extern s32 DynamicCast();
extern s32 target_020c0544;
extern s32 target_020c0588;
extern s32 target_021a2bac;
extern s32 target_021a2c48;
extern s32 target_021a2c50;
extern s32 ClampInt_021de4e0();
extern s32 CopySoundTrackIcon();
extern s32 UploadDrumPreviewTiles();
extern s32 StartPanelScrollTracks();
extern s32 target_021e8754();
extern s32 CopyTrackRowToScene2B9A9();
extern s32 CopyTrackSettingsFromEditorAlt();
extern s32 CopyTrackRowToScene2BABD();
extern s32 PlaySoundEditorOpenCloseSound();
extern s32 CopySceneTrackRowToSave();
extern s32 CopySelectedNotes();
extern s32 PasteSelectedNotes();
extern s32 ShowTrackSelectionControls();
extern s32 DrawScoreGridTiles();
extern s32 RefreshScoreNoteSprites();
extern s32 target_021eaa44();
extern s32 target_021eac94();
extern s32 SetMusicSettingSpriteFrame107();
extern s32 SetMusicSettingSpriteFrame10C();
extern s32 SetMusicCursorPosition();
extern s32 UpdateNoteSelectionHighlight_021eaf3c();
extern s32 UpdatePlayheadSprites();
extern s32 PositionSoundPanelWidget();
extern s32 UpdateSoundPanelSelectionFlag();
extern s32 RemoveDuplicateDrumNotes();
extern s32 ResetTrackPan();
extern s32 IsSoundSlotEnabled();

void ShowSoundEditorControl_021e77e4(void *arg0) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    s8 outgoing_0;
    s32 temp_r1;
    s32 var_r5;

    outgoing_0 = 1;
    ShowControlWithParams((s32) (arg0 + 0x22B34), 2, 0x10, 1, outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_02207820, s32 *, 0x208);
        point.y = VOL_FIELD(&target_02207820, s32 *, 0x20C) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x22BE8)) = point;
    }
    var_r5 = 0;
    do {
        NNS_SndPlayerStopSeqByPlayerNo(var_r5 + 0xB, 0x10);
        var_r5 += 1;
    } while (var_r5 < 4);
    NNS_SndPlayerStopSeqByPlayerNo(0xF, 0x10);
}
