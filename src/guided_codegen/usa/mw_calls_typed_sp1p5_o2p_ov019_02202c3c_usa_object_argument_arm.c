/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenEditorObjectSlotPanel ov019_02202c3c_usa_object_argument
#define SetAnimationActive target_0200ee2c
#define LoadBackgroundDefault target_02007f08
#define IsEditorRuleSet target_02030ad8
#define SeekControlAnimationToEnd target_0200e360
#define LoadTwoResources target_0200136c
#define SetControlVisibility target_0200ea20
#define SetControlPositionAndRefresh target_0200ef44
#define DrawMenuRowMessages_021f7188 target_021f7188
#define LoadEditorToolbarTilesBottom target_021f7734
#define LoadEditorRowTilesOffset30 target_021f77a8
#define LoadEditorMenuRowsTilemap target_021f84ec
#define RefreshEditorSlotButtons target_021fccf0
#define ShowSlidingEditorControl_02203498 target_02203498
#define SetEditorInputMode1 target_022043bc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern M2C_UNK target_021cad24;
extern s32 target_021a0a6c;
extern s32 target_0220f170;
extern s32 target_0220f31c;
extern s32 target_0220f328;
s32 IsEditorRuleSet(s32, s32);
u32 SeekControlAnimationToEnd(void *);
void LoadTwoResources(M2C_UNK *);
void LoadBackgroundDefault(M2C_UNK *, s32, M2C_UNK *, s32);
void SetControlVisibility(void *, s32);
void SetAnimationActive(void *, s32);
void SetControlPositionAndRefresh(void *, s16, s16);
void DrawMenuRowMessages_021f7188(void *);
void LoadEditorToolbarTilesBottom(void *);
void LoadEditorRowTilesOffset30(void *);
void LoadEditorMenuRowsTilemap(void *);
void RefreshEditorSlotButtons(void *);
void ShowSlidingEditorControl_02203498(void *, void *, s32, s32);
void SetEditorInputMode1();

void OpenEditorObjectSlotPanel(void *arg0, s32 arg1) {
    s32 temp_r2;

    M2C_FIELD(arg0, s32 *, 0x2B808) = 0;
    M2C_FIELD(arg0, s32 *, 0x2B850) = 0;
    M2C_FIELD(arg0, u8 *, 0x58) = (u8) (M2C_FIELD(arg0, u8 *, 0x58) | 0x80);
    SetEditorInputMode1(arg0);
    SetControlVisibility(arg0 + 0x15158, 1);
    temp_r2 = (M2C_FIELD(arg0, s32 *, 0x2B76C) * 0x170) + (s32) (arg0 + 0x148B8);
    SetControlPositionAndRefresh(arg0 + 0x15158, M2C_FIELD(temp_r2, s16 *, 0x14), M2C_FIELD(temp_r2, s16 *, 0x16));
    ShowSlidingEditorControl_02203498(arg0, arg0 + 0x147E0, arg1, 1);
    SetAnimationActive(arg0 + 0x2DA8, 1);
    SetAnimationActive(arg0 + 0x2F18, IsEditorRuleSet(M2C_FIELD(&target_021cad24, s32 *, 0xB2C), M2C_FIELD(arg0, s32 *, 0x2B76C)));
    SetAnimationActive(arg0 + 0x3088, 0);
    SetAnimationActive(arg0 + 0x37B8, 0);
    SetAnimationActive(arg0 + 0x3A98, 0);
    SetAnimationActive(arg0 + 0x4058, 0);
    SetAnimationActive(arg0 + 0x41C8, 0);
    SetAnimationActive(arg0 + 0x4338, 0);
    SetAnimationActive(arg0 + 0x44A8, 0);
    SetAnimationActive(arg0 + 0x5308, 0);
    SetAnimationActive(arg0 + 0x5478, 0);
    SeekControlAnimationToEnd(arg0 + 0x4058);
    SetAnimationActive(arg0 + 0x4BD8, 0);
    SetAnimationActive(arg0 + 0x4D48, 0);
    SetAnimationActive(arg0 + 0x4EB8, 0);
    LoadTwoResources(&target_0220f170);
    LoadBackgroundDefault(&target_021a0a6c, 0x34, &target_0220f31c, 0);
    LoadBackgroundDefault(&target_021a0a6c, 0x18, &target_0220f328, 0);
    DrawMenuRowMessages_021f7188(arg0);
    LoadEditorToolbarTilesBottom(arg0);
    LoadEditorRowTilesOffset30(arg0);
    LoadEditorMenuRowsTilemap(arg0);
    RefreshEditorSlotButtons(arg0);
}
