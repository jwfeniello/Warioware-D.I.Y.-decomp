/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructRecordScene ov008_021de4e0_usa_m2c_sweep_sp2p4_byte
#define OpenCategoryRecordWhenReady ov008_021e0e6c_usa_m2c_sweep_sp2p4_byte
#define CommitRecordSlotSave ov008_021e0f7c_usa_m2c_sweep_sp2p4_byte
#define SelectRecordSlotAndRefreshPreview ov008_021e1748_usa_m2c_sweep_sp2p4_natural
#define ShowRecordScenePrompt_021e209c ov008_021e209c_usa_m2c_sweep_sp2p4_natural
#define ConstructArrayElements target_020b5f70
#define ConstructMenuControlBaseB target_0200feb4
#define ConstructWidgetList_02011758 target_02011758
#define DestructWidget_02012898 target_02012898
#define SeekControlAnimationToEnd target_0200e360
#define ConstructSceneControlBase target_02008c18
#define SetControlVisibility target_0200ea20
#define ConstructImageBuffer target_01ff81c4
#define InitSoundHandle target_02005b54
#define StartScreenFadeOnce target_02005f30
#define CheckFileExistsWhenIdle target_0200604c
#define LoadScreenTilemap target_02009380
#define GetMessageString target_0200c3cc
#define IsStorageFlag2Clear target_02039df4
#define DestructImageBuffer target_01ff81fc
#define ResetAnimationIfActive target_0200e460
#define DrawEditorPromptBackground target_02038ca0
#define RefreshSelectedRecordPreview target_021e2d8c
#define UpdateRecordSlotActions target_021e2f18
#define FocusSelectedRecordSlot target_021e3118
#define DrawRecordSlotEntry target_021e3244
#define LoadTwoResources target_0200136c
#define ConstructResourceHandle target_0200138c
#define CloseControlIfOpen target_0200e4a4
#define SetAnimationActive target_0200ee2c
#define SetEntryAnimation target_02011960
#define ConstructListControl target_02011f90
#define InitWidgetArray target_0201683c
#define InitPreviewDescriptor target_02016854
#define GetSpriteTileOffsetForEngine target_020168f8
#define SetModeIfChanged target_020176c4
#define CommitSaveWithWorkerSync target_0202c25c
#define ConstructSceneBaseControls target_02035084
#define ActivateButtonAndPlaySound target_02037bd4
#define ConstructPromptSprite target_02039e10
#define ConstructSceneMenuControls target_0203a888
#define OpenCategoryRecordScreen target_021e08e0
#define RenderRecordSlotPreviews target_021e2c6c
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
 ConstructImageBuffer();
 DestructImageBuffer();
 LoadTwoResources();
 ConstructResourceHandle();
 InitSoundHandle();
 StartScreenFadeOnce();
 CheckFileExistsWhenIdle();
 ConstructSceneControlBase();
 LoadScreenTilemap();
 SeekControlAnimationToEnd();
 ResetAnimationIfActive();
 CloseControlIfOpen();
 SetControlVisibility();
 SetAnimationActive();
 ConstructMenuControlBaseB();
 SetEntryAnimation();
 ConstructListControl();
 InitWidgetArray();
 InitPreviewDescriptor();
 GetSpriteTileOffsetForEngine();
 SetModeIfChanged();
 CommitSaveWithWorkerSync();
 ConstructSceneBaseControls();
 ActivateButtonAndPlaySound();
 DrawEditorPromptBackground();
 ConstructPromptSprite();
 ConstructSceneMenuControls();
 ConstructArrayElements();
 OpenCategoryRecordScreen();
 RenderRecordSlotPreviews();
 RefreshSelectedRecordPreview();
 UpdateRecordSlotActions();
 FocusSelectedRecordSlot();
 DrawRecordSlotEntry();
M2C_UNK ConstructWidgetList_02011758();
M2C_UNK DestructWidget_02012898();
extern M2C_UNK target_020ca010;
extern M2C_UNK target_021a0ad0;
extern M2C_UNK target_021a2760;
extern M2C_UNK target_021a2d24;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021e5710;
extern M2C_UNK target_021e5978;
extern M2C_UNK target_021e59d8;
extern M2C_UNK target_021e5a48;
extern M2C_UNK target_021e63a4;
extern M2C_UNK target_021e64e4;
extern M2C_UNK target_021e64f4;
extern M2C_UNK target_021e6504;
extern s32 target_021a2bec;
extern s32 target_021a2c34;
s32 GetMessageString();
s32 IsStorageFlag2Clear();

void * ConstructRecordScene(void *arg0) {
    ConstructResourceHandle(((void *)arg0) + 0x3B19C);
    ConstructSceneBaseControls(arg0, &target_021e5710);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e5978;
    M2C_FIELD(arg0, M2C_UNK **, 0x3B19C) = &target_021e5a48;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e59d8;
    ConstructArrayElements(((void *)arg0) + 0x224D8, 2, 0x28, ConstructImageBuffer, DestructImageBuffer);
    ConstructImageBuffer(((void *)arg0) + 0x22528);
    ConstructArrayElements(((void *)arg0) + 0x22550, 4, 0x28, ConstructImageBuffer, DestructImageBuffer);
    ConstructSceneControlBase(((void *)arg0) + 0x225F0);
    ConstructSceneControlBase(((void *)arg0) + 0x22604);
    ConstructSceneControlBase(((void *)arg0) + 0x22618);
    ConstructSceneControlBase(((void *)arg0) + 0x2262C);
    ConstructSceneControlBase(((void *)arg0) + 0x22640);
    InitSoundHandle(((void *)arg0) + 0x22654);
    InitSoundHandle(((void *)arg0) + 0x2265C);
    InitSoundHandle(((void *)arg0) + 0x22664);
    ConstructMenuControlBaseB(((void *)arg0) + 0x2266C);
    ConstructArrayElements(((void *)arg0) + 0x22744, 0xB, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(((void *)arg0) + 0x23714);
    ConstructArrayElements(((void *)arg0) + 0x237EC, 0xD, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(((void *)arg0) + 0x24A9C);
    ConstructArrayElements(((void *)arg0) + 0x24B74, 5, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(((void *)arg0) + 0x252A4);
    ConstructArrayElements(((void *)arg0) + 0x2537C, 4, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(((void *)arg0) + 0x2593C);
    ConstructArrayElements(((void *)arg0) + 0x25A14, 0x12, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(((void *)arg0) + 0x273F4);
    ConstructArrayElements(((void *)arg0) + 0x274CC, 0x22, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(((void *)arg0) + 0x2A5AC);
    ConstructArrayElements(((void *)arg0) + 0x2A684, 0x30, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(((void *)arg0) + 0x2EB84);
    ConstructArrayElements(((void *)arg0) + 0x2EC5C, 8, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(((void *)arg0) + 0x2F7DC);
    ConstructPromptSprite(((void *)arg0) + 0x2F8B4);
    ConstructListControl(((void *)arg0) + 0x2FA44);
    InitWidgetArray(((void *)arg0) + 0x2FB44);
    ConstructSceneMenuControls(((void *)arg0) + 0x2FB50);
    M2C_FIELD(arg0, s32 *, 0x224C8) = 0;
    M2C_FIELD(arg0, s32 *, 0x224CC) = 0;
    M2C_FIELD(arg0, s32 *, 0x224D0) = 0;
    M2C_FIELD(arg0, s32 *, 0x224D4) = 0;
    M2C_FIELD(arg0, s32 *, 0x2FB24) = -1;
    return arg0;
}

void OpenCategoryRecordWhenReady(void *arg0) {
    OpenCategoryRecordScreen();
    switch (target_021a2c34) {
    case 0:
        CheckFileExistsWhenIdle(&target_020ca010, 0x16);
        if (IsStorageFlag2Clear() != 0) {
            StartScreenFadeOnce(&target_020ca010, 0x161);
        }
        break;
    case 1:
        CheckFileExistsWhenIdle(&target_020ca010, 0x17);
        if (IsStorageFlag2Clear() != 0) {
            StartScreenFadeOnce(&target_020ca010, 0x162);
        }
        break;
    case 2:
        CheckFileExistsWhenIdle(&target_020ca010, 0x18);
        if (IsStorageFlag2Clear() != 0) {
            StartScreenFadeOnce(&target_020ca010, 0x163);
        }
        break;
    }
    SeekControlAnimationToEnd(((void *)arg0) + 0xC84);
    SeekControlAnimationToEnd(((void *)arg0) + 0x237EC);
    SeekControlAnimationToEnd(((void *)arg0) + 0x23C3C);
    SeekControlAnimationToEnd(((void *)arg0) + 0x23DAC);
    SeekControlAnimationToEnd(((void *)arg0) + 0x23F1C);
    SeekControlAnimationToEnd(((void *)arg0) + 0x2408C);
    SeekControlAnimationToEnd(((void *)arg0) + 0x241FC);
}

void CommitRecordSlotSave(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0x58) = (u8) (M2C_FIELD(arg0, u8 *, 0x58) & ~0x80);
    if (M2C_FIELD(&target_021cad24, u8 *, 0xB08) != 0) {
        CommitSaveWithWorkerSync(&target_021a2d24);
    }
    SetEntryAnimation((void *) ((M2C_FIELD(arg0, s32 *, 0x2FB24) * 0x170) + (s32) (((void *)arg0) + 0x24B74)), 0, 0);
    M2C_FIELD(arg0, s32 *, 0x2FB24) = -1;
    RenderRecordSlotPreviews(arg0);
    RefreshSelectedRecordPreview(arg0);
    UpdateRecordSlotActions(arg0);
    FocusSelectedRecordSlot(arg0);
    DrawRecordSlotEntry(arg0);
    DrawEditorPromptBackground(arg0, ((void *)arg0) + 0x22528, GetMessageString(&target_021a2760, target_021a2c34 + 0x3000B));
}

void SelectRecordSlotAndRefreshPreview(void *arg0, void *arg1) {
    if (M2C_FIELD(arg0, s32 *, 0x2FB24) != -1) {
        return;
    }
    if (target_021a2bec == M2C_FIELD(arg1, u8 *, 0xBC)) {
        return;
    }
    ActivateButtonAndPlaySound(arg0, arg1, 0, 0, 0);
    target_021a2bec = (s32) M2C_FIELD(arg1, u8 *, 0xBC);
    RefreshSelectedRecordPreview(arg0);
    UpdateRecordSlotActions(arg0);
    FocusSelectedRecordSlot(arg0);
    DrawRecordSlotEntry(arg0);
    InitPreviewDescriptor(arg0 + 0x2FB44, (target_021a2bec * 0x28) + (s32) (arg0 + 0x224D8), 0x27, 1);
    GetSpriteTileOffsetForEngine(arg0 + 0x2FB44);
}

void ShowRecordScenePrompt_021e209c(void *arg0) {
    SetControlVisibility(arg0 + 0x2FB50, 0);
    LoadTwoResources(&target_021e63a4);
    switch (target_021a2c34) {
    case 0:
        LoadScreenTilemap(&target_021a0ad0, &target_021e64e4, 0, 0);
        break;
    case 1:
        LoadScreenTilemap(&target_021a0ad0, &target_021e64f4, 0, 0);
        break;
    case 2:
        LoadScreenTilemap(&target_021a0ad0, &target_021e6504, 0, 0);
        break;
    }
    SetControlVisibility(arg0 + 0x252A4, 1);
    SetAnimationActive(arg0 + 0x237EC, 1);
    ResetAnimationIfActive(arg0 + 0x237EC);
    SetControlVisibility(arg0 + 0x23C3C, 1);
    SetControlVisibility(arg0 + 0x23DAC, 1);
    CloseControlIfOpen(arg0 + 0x23C3C);
    M2C_FIELD(arg0, u8 *, 0x23C68) = (u8) ((M2C_FIELD(arg0, u8 *, 0x23C68) & ~1) | 1);
    ResetAnimationIfActive(arg0 + 0x23C3C);
    DrawEditorPromptBackground(arg0, arg0 + 0x22528, GetMessageString(&target_021a2760, target_021a2c34 + 0x3000B));
    SetModeIfChanged(arg0 + 0x22E4, GetMessageString(&target_021a2760, target_021a2c34 + 0x40003));
}

