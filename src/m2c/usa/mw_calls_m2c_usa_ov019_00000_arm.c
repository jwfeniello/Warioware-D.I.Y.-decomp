/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshEditorModePanelA ov019_021e583c_usa_m2c
#define CallWithFlagFalse ov019_021e330c_usa_m2c
#define FadeInScreen_021e0738 ov019_021e0738_usa_m2c
#define FadeOutScreen_021e0710 ov019_021e0710_usa_m2c
#define ExitEditorSceneAndCommitSave_021e031c ov019_021e031c_usa_m2c
#define RefreshEditorModePanelB ov019_021e5f58_usa_m2c
#define CallSceneManagerFunc0202fee4_021e029c ov019_021e029c_usa_m2c
#define ProcessField53138 ov019_021e023c_usa_m2c
#define CallSceneManagerFunc02030260 ov019_021e0250_usa_m2c
#define LoadEditorPanelTiles_Surface25A0 target_021f697c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define DrawMenuRowMessages_021f6a54 target_021f6a54
#define DrawMenuRowMessages_021f7188 target_021f7188
#define LoadEditorModePanelTilemapA target_021f7d38
#define LoadEditorMenuRowsTilemap target_021f84ec
#define RefreshObjectSlotEditButtons target_021fab54
#define RefreshEditorRecordButtons target_021fae68
#define RefreshEditorSlotButtons target_021fccf0
#define RefreshEditorListEntryButtons target_021fd060
#define SetPairAndClear target_01ff8178
#define SetWidgetByteA94IfPrimary target_0202a4ec
#define CommitSaveWithWorkerSync target_0202c25c
#define CopyRecordBlockE5B9 target_0202fee4
#define CopyMicrogameObjectNames target_02030260
#define CallInitializeScenePromptControls target_0203566c
#define SceneInit_021e078c target_021e078c
#define SetEditorPanelInputDisabled target_021e31d0
#define PrepareLessonTemplateRules target_0220672c
#define GetMenuSlotStateSecondary target_0202a4fc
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


 SetPairAndClear();
 MoveWidgetToAbsolutePositionAlt();
 SetWidgetByteA94IfPrimary();
 CommitSaveWithWorkerSync();
 CopyRecordBlockE5B9();
 CopyMicrogameObjectNames();
 CallInitializeScenePromptControls();
 SceneInit_021e078c();
 SetEditorPanelInputDisabled();
 target_021f1b0c();
 target_021f33e4();
 LoadEditorPanelTiles_Surface25A0();
 DrawMenuRowMessages_021f6a54();
 DrawMenuRowMessages_021f7188();
 LoadEditorModePanelTilemapA();
 LoadEditorMenuRowsTilemap();
 RefreshObjectSlotEditButtons();
 RefreshEditorRecordButtons();
 RefreshEditorSlotButtons();
 RefreshEditorListEntryButtons();
 PrepareLessonTemplateRules();
extern M2C_UNK target_021a2d24;
extern M2C_UNK target_021b5d24;
extern M2C_UNK target_021cad24;
extern s32 target_021a2c24;
extern s32 target_021c5d24;
extern u8 target_021a2b70;
s32 GetMenuSlotStateSecondary();

void RefreshEditorModePanelA(void *arg0) {
    s32 temp_r2;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 temp_r6;
    s32 temp_r6_2;

    temp_r2 = M2C_FIELD(arg0, s32 *, 0x2B730);
    switch (temp_r2) {
    case 0x1:
        DrawMenuRowMessages_021f6a54();
        LoadEditorModePanelTilemapA(arg0);
        RefreshObjectSlotEditButtons(arg0);
        break;
    case 0xD:
        temp_r5 = M2C_FIELD(arg0, s32 *, 0x2B858);
        temp_r6 = M2C_FIELD(arg0, s32 *, 0x2B85C);
        target_021f1b0c(arg0, 0, 0x11, 1);
        M2C_FIELD(arg0, s32 *, 0x2B858) = temp_r5;
        M2C_FIELD(arg0, s32 *, 0x2B85C) = temp_r6;
        LoadEditorPanelTiles_Surface25A0(arg0, 0x17, 1, M2C_FIELD(arg0, s32 *, 0x2B858) + M2C_FIELD(arg0, s32 *, 0x2B864), M2C_FIELD(arg0, s32 *, 0x2B868));
        RefreshEditorRecordButtons(arg0);
        break;
    case 0x40:
        DrawMenuRowMessages_021f7188();
        LoadEditorMenuRowsTilemap(arg0);
        RefreshEditorSlotButtons(arg0);
        break;
    case 0x41:
        temp_r5_2 = M2C_FIELD(arg0, s32 *, 0x2B858);
        temp_r6_2 = M2C_FIELD(arg0, s32 *, 0x2B85C);
        target_021f33e4(arg0, 0, 0x11, 1);
        M2C_FIELD(arg0, s32 *, 0x2B858) = temp_r5_2;
        M2C_FIELD(arg0, s32 *, 0x2B85C) = temp_r6_2;
        LoadEditorPanelTiles_Surface25A0(arg0, 0x17, 1, M2C_FIELD(arg0, s32 *, 0x2B858) + M2C_FIELD(arg0, s32 *, 0x2B864), M2C_FIELD(arg0, s32 *, 0x2B868));
        RefreshEditorListEntryButtons(arg0);
        break;
    }
    M2C_FIELD(arg0, u8 *, 0x58) = (u8) (M2C_FIELD(arg0, u8 *, 0x58) & ~0x80);
}

void CallWithFlagFalse(void *arg0) {
    SetEditorPanelInputDisabled(arg0, 0);
}

void FadeInScreen_021e0738(s32 arg0) {
    MoveWidgetToAbsolutePositionAlt(arg0 + 0x6E98, 0, 0, 8, 4);
}

void FadeOutScreen_021e0710(s32 arg0) {
    MoveWidgetToAbsolutePositionAlt(arg0 + 0x6E98, 0, -0x20, 8, 4);
}

void ExitEditorSceneAndCommitSave_021e031c(void *arg0) {
    s32 temp_r4;

    CallInitializeScenePromptControls();
    if (target_021a2c24 == 4) {
        target_021a2b70 = 1;
        PrepareLessonTemplateRules(arg0);
        temp_r4 = M2C_FIELD(&target_021cad24, s32 *, 0xB54);
        if (GetMenuSlotStateSecondary(&target_021a2d24, 0, temp_r4) == 1) {
            SetWidgetByteA94IfPrimary(&target_021a2d24, 0, temp_r4, 2);
            CommitSaveWithWorkerSync(&target_021a2d24);
        }
    }
    SceneInit_021e078c(arg0);
}

void RefreshEditorModePanelB(void *arg0) {
    s32 temp_r2;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 temp_r6;
    s32 temp_r6_2;

    temp_r2 = M2C_FIELD(arg0, s32 *, 0x2B730);
    switch (temp_r2) {
    case 0x1:
        DrawMenuRowMessages_021f6a54();
        LoadEditorModePanelTilemapA(arg0);
        RefreshObjectSlotEditButtons(arg0);
        break;
    case 0xD:
        temp_r5 = M2C_FIELD(arg0, s32 *, 0x2B858);
        temp_r6 = M2C_FIELD(arg0, s32 *, 0x2B85C);
        target_021f1b0c(arg0, 0, 0x11, 1);
        M2C_FIELD(arg0, s32 *, 0x2B858) = temp_r5;
        M2C_FIELD(arg0, s32 *, 0x2B85C) = temp_r6;
        LoadEditorPanelTiles_Surface25A0(arg0, 0x17, 1, M2C_FIELD(arg0, s32 *, 0x2B858) + M2C_FIELD(arg0, s32 *, 0x2B864), M2C_FIELD(arg0, s32 *, 0x2B868));
        RefreshEditorRecordButtons(arg0);
        break;
    case 0x40:
        DrawMenuRowMessages_021f7188();
        LoadEditorMenuRowsTilemap(arg0);
        RefreshEditorSlotButtons(arg0);
        break;
    case 0x41:
        temp_r5_2 = M2C_FIELD(arg0, s32 *, 0x2B858);
        temp_r6_2 = M2C_FIELD(arg0, s32 *, 0x2B85C);
        target_021f33e4(arg0, 0, 0x11, 1);
        M2C_FIELD(arg0, s32 *, 0x2B858) = temp_r5_2;
        M2C_FIELD(arg0, s32 *, 0x2B85C) = temp_r6_2;
        LoadEditorPanelTiles_Surface25A0(arg0, 0x17, 1, M2C_FIELD(arg0, s32 *, 0x2B858) + M2C_FIELD(arg0, s32 *, 0x2B864), M2C_FIELD(arg0, s32 *, 0x2B868));
        RefreshEditorListEntryButtons(arg0);
        break;
    }
    M2C_FIELD(arg0, u8 *, 0x58) = (u8) (M2C_FIELD(arg0, u8 *, 0x58) & ~0x80);
}

void CallSceneManagerFunc0202fee4_021e029c(void) {
    CopyRecordBlockE5B9(&target_021b5d24, target_021c5d24);
}

void ProcessField53138(s32 arg0) {
    SetPairAndClear(arg0 + 0x53138);
}

void CallSceneManagerFunc02030260(void) {
    CopyMicrogameObjectNames(&target_021b5d24, target_021c5d24);
}

