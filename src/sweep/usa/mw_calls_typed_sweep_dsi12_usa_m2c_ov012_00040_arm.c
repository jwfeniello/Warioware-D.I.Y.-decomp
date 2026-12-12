/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetCreationModeScene ov012_021e5c40_usa_m2c_sweep_dsi12_byte
#define CreateMicrogamePreviewRuntime target_021e7014
#define RefreshObjectSlotButtons target_021e8460
#define CopyTilesWithDefault target_01ff87cc
#define PlaySoundEffect target_02005ba4
#define ClearMicrogameScriptData target_020302c0
#define InitBothTrackEntries target_020304f0
#define ResetAllMicrogameObjects target_02030688
#define ResetAllMicrogameSlots target_0203075c
#define ClearRecordFlags25 target_020307c4
#define ResetCreationPreviewControls target_021e2acc
#define LoadCreationObjectPreview target_021e7150
#define DrawEditorTextFieldSprites target_021e74ec
#define DrawCreationModeBackgrounds target_021e787c
#define RefreshCreationModeStatusDisplay target_021e7c8c
#define ShowCreationModeEntryControl target_021e8370
#define DrawSongOverviewNotes target_021e8c5c
#define GetSpriteTileNumber target_0200aa84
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 CopyTilesWithDefault();
 PlaySoundEffect();
 ClearMicrogameScriptData();
 InitBothTrackEntries();
 ResetAllMicrogameObjects();
 ResetAllMicrogameSlots();
 ClearRecordFlags25();
 ResetCreationPreviewControls();
 CreateMicrogamePreviewRuntime();
 LoadCreationObjectPreview();
 DrawEditorTextFieldSprites();
 DrawCreationModeBackgrounds();
 RefreshCreationModeStatusDisplay();
 ShowCreationModeEntryControl();
 RefreshObjectSlotButtons();
 DrawSongOverviewNotes();
 target_021e914c();
extern M2C_UNK *target_021cb850;
extern M2C_UNK target_021cad24;
extern s32 target_021a2ca4;
extern s32 target_021a2ca8;
s32 GetSpriteTileNumber();

void ResetCreationModeScene(void *arg0) {
    s16 temp_r1;

    temp_r1 = M2C_FIELD(arg0, s16 *, 0x296A);
    switch (temp_r1) {
    case 0:
        if (target_021a2ca8 == 0) {
            ClearMicrogameScriptData(M2C_FIELD(&target_021cad24, s32 *, 0xB2C));
            CreateMicrogamePreviewRuntime(arg0);
            RefreshObjectSlotButtons(arg0);
            ShowCreationModeEntryControl(arg0, 0);
        }
        break;
    case 1:
        ResetCreationPreviewControls(arg0, 0);
        InitBothTrackEntries(M2C_FIELD(&target_021cad24, s32 *, 0xB2C));
        DrawSongOverviewNotes(arg0);
        target_021e914c(arg0);
        break;
    case 2:
        if (target_021a2ca4 == 0) {
            ResetAllMicrogameObjects(target_021cb850);
            ResetAllMicrogameSlots(target_021cb850);
            CreateMicrogamePreviewRuntime(arg0);
            CopyTilesWithDefault(((void *)arg0) + 0x2618, 0x18, GetSpriteTileNumber(((void *)arg0) + 0x17A3C) << 7);
            LoadCreationObjectPreview(arg0);
            RefreshObjectSlotButtons(arg0);
        } else {
            ClearRecordFlags25(M2C_FIELD(&target_021cad24, s32 *, 0xB2C));
            DrawEditorTextFieldSprites(arg0);
        }
        break;
    }
    DrawCreationModeBackgrounds(arg0);
    RefreshCreationModeStatusDisplay(arg0);
    PlaySoundEffect(((void *)arg0) + 0x285C, 0x24);
}

