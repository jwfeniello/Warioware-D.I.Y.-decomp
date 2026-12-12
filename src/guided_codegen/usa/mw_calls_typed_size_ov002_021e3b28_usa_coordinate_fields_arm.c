/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartMenuCursorTransition ov002_021e3b28_usa_coordinate_fields
#define ActivateButtonAndPlaySound target_02037bd4
#define StartCursorTransition target_021e63c8
#define PlaySoundEffect target_02005ba4
#define SetControlVisibility target_0200ea20
#define MoveControlToControl target_0200ef78
#define RestartControlAnimation target_0200f274
#define SetWidgetListVisibility target_020116a4
#define SetEntryAnimation target_02011960
#define SetMenuEntryStatus target_0202a478
#define CancelPendingSaveOperation target_0202c010
#define CommitSaveWithWorkerSync target_0202c25c
#define ClearBuffer100 target_0202d760
#define ConfigurePromptWindow_0203812c target_0203812c
#define ConfigurePromptActions_02038290 target_02038290
#define SetSelectionPromptLayout target_02038880
#define SizePromptToText target_020388fc
#define SaveData target_020401b0
#define RefreshShopButtons target_020402d4
#define CopyRecordPreviewTiles target_02042790
#define SetMenuControlsVisibility target_020463c0
#define ComputeMenuWindowCoordinates target_02046830
#define AnimateWidgetModeTransition_Anim8D target_021e23e0
#define AnimateWidgetModeTransition_Anim8F target_021e2548
#define AnimateMenuSlotTransition target_021e59cc
#define SetSelectedEntryPanelCallback target_021e5c04
#define RefreshMenuPanelLayout target_021e5ce4
#define AnimateMenuTileExit target_021e6104
#define ShowMenuEntryControl target_021e647c
#define LoadMenuScreenBackgrounds target_021e69a8
#define RefreshMenuSlotVisibility target_021e72a0
#define LoadMenuSlotTilemap target_021e74ac
#define SetPairedWidgetVisibility target_021e9b38
#define SetMenuEntryAnimationState target_021eb1ec
#define StartMenuZoom target_021eb2c8
#define LoadMenuTimingSettings target_021ec7e4
#define UnlockFinalMenuEntries target_021e26b0
#define GetMessageString target_0200c3cc
#define GetMenuEntryStatus target_0202a48c
#define UpdatePreviewWorker target_0202c054
#define IsValidArchiveHeader target_0202da58
#define CheckShopRecordAvailable target_02040038
#define IsSaveRecordMatchDefault target_02040060
#define IsSaveRecordMatch target_02040094
#define IsValidSlotIndex target_021de4e0
#define IsMenuUnlockFlagSet target_021e9774
#define HasNonEmptyShopSlotEntry target_021e97a4
#define CanUseSelectedMenuEntry target_021ec65c
#define IsCurrentEntryFlagSet target_021ec6a8
#define GetMenuBadgeIndex target_021ec6dc
#define SetAnimationActive target_0200ee2c
#define DynamicCast target_020b6384
#define GetRankedMenuRecord target_021eb42c
#define ShowShopRecordResultPrompt target_021e4448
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
typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;
M2C_UNK PlaySoundEffect();
M2C_UNK SetControlVisibility();
M2C_UNK MoveControlToControl();
M2C_UNK RestartControlAnimation();
M2C_UNK SetWidgetListVisibility();
M2C_UNK SetEntryAnimation();
M2C_UNK SetMenuEntryStatus();
M2C_UNK CancelPendingSaveOperation();
M2C_UNK CommitSaveWithWorkerSync();
M2C_UNK ClearBuffer100();
M2C_UNK ActivateButtonAndPlaySound();
M2C_UNK ConfigurePromptWindow_0203812c();
M2C_UNK ConfigurePromptActions_02038290();
M2C_UNK SetSelectionPromptLayout();
M2C_UNK SizePromptToText();
M2C_UNK SaveData();
M2C_UNK RefreshShopButtons();
M2C_UNK CopyRecordPreviewTiles();
M2C_UNK SetMenuControlsVisibility();
M2C_UNK ComputeMenuWindowCoordinates();
M2C_UNK AnimateWidgetModeTransition_Anim8D();
M2C_UNK AnimateWidgetModeTransition_Anim8F();
M2C_UNK AnimateMenuSlotTransition();
M2C_UNK SetSelectedEntryPanelCallback();
M2C_UNK RefreshMenuPanelLayout();
M2C_UNK AnimateMenuTileExit();
M2C_UNK StartCursorTransition();
M2C_UNK ShowMenuEntryControl();
M2C_UNK LoadMenuScreenBackgrounds();
M2C_UNK RefreshMenuSlotVisibility();
M2C_UNK LoadMenuSlotTilemap();
M2C_UNK SetPairedWidgetVisibility();
M2C_UNK SetMenuEntryAnimationState();
M2C_UNK StartMenuZoom();
M2C_UNK LoadMenuTimingSettings();
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020c0544;
extern M2C_UNK target_020c0588;
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_0219f010;
extern M2C_UNK target_021a2760;
extern M2C_UNK target_021a2d24;
extern M2C_UNK target_021a5a97;
extern M2C_UNK target_021a5d24;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021ef7c0;
extern s32 target_021a2b94;
extern s32 target_021a2bdc;
extern s32 target_021a2be0;
extern s32 target_021a2c04;
extern s32 target_021a2c7c;
extern s32 target_021a2cc0;
extern s32 target_021a2cc4;
extern s32 target_021a5850;
extern s32 UnlockFinalMenuEntries();
extern s8 target_020c0b56;
extern u32 target_021a2c60;
extern u8 target_021a2b68;
s32 GetMessageString();
s32 GetMenuEntryStatus();
s32 UpdatePreviewWorker();
s32 IsValidArchiveHeader();
s32 CheckShopRecordAvailable();
s32 IsSaveRecordMatchDefault();
s32 IsSaveRecordMatch();
s32 IsValidSlotIndex();
s32 IsMenuUnlockFlagSet();
s32 HasNonEmptyShopSlotEntry();
s32 CanUseSelectedMenuEntry();
s32 IsCurrentEntryFlagSet();
s32 GetMenuBadgeIndex();
u32 SetAnimationActive();
void * DynamicCast();
void * GetRankedMenuRecord();
void ShowShopRecordResultPrompt();

void StartMenuCursorTransition(void *arg0, M2C_UNK arg1) {
    Copy2 local_4_2;



    if (((s32) target_021a2cc4 >= 0) && ((s32) target_021a2cc4 < 0x16)) {
        ActivateButtonAndPlaySound(arg0, arg1, 0, 1, 0);
        local_4_2 = M2C_FIELD(&target_021ef7c0, const Copy2 *, 0x2E8);
        local_4_2.word[1] -= 0x70;
        StartCursorTransition(arg0, local_4_2, 0);
    }
}
