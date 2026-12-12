/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshMenuEntryDisplay ov002_021e812c_usa_cache_types
#define SetControlVisibility target_0200ea20
#define MoveControlToControl target_0200ef78
#define SortMenuEntriesByScore target_021eb5e4
#define IsMenuStateIdle target_02034e88
#define RefreshMenuEntryTextTables target_021eb9d4
#define GetMessageString target_0200c3cc
#define SeekControlAnimationToEnd target_0200e360
#define UpdateAnimationTimer target_0200d814
#define SetAnimationActive target_0200ee2c
#define SetEntryAnimation target_02011960
#define LoadMenuBackgroundResources target_02040bd0
#define LayoutKeyboardTextControls target_020422a8
#define SetMenuMessageTextExpanded target_02043ae4
#define SetMenuPanelControlsVisibility target_021e751c
#define UpdateMenuEntryTabsAndPreview target_021e832c
#define DrawMenuEntryDetails target_021e8550
#define RefreshMenuEntryAndChildren target_021ea6d4
#define SceneThunk_InitScene_021ed30c target_021ed30c
#define Thunk_DeletingDestructMicrogameScene_021ed32c target_021ed32c
#define GetSpriteShapeSizeIndex target_02007eb0
#define GetBackgroundLayerIndex target_02009c9c
#define IsValidSlotIndex target_021de4e0
#define GetMenuBadgeIndex target_021ec6dc
#define ShowMenuEntryDetailPanel target_021e96a8
#define HasNonEmptyShopSlotEntry target_021e97a4
#define CopyTilesWithDefault target_01ff87cc
#define QueueCanvasToVramDmaCopy target_01ff87fc
#define LoadTwoResources target_0200136c
#define ApplyDisplaySettings target_02003e9c
#define LoadPaletteData target_02007a08
#define LoadBackgroundDefault target_02007f08
#define LoadBackgroundGraphicsFromHeader target_02008154
#define DmaCopyGraphicsTiles_020084d0 target_020084d0
#define LoadCharacterGraphicsFile target_020088e0
#define ReleaseTileBuffer target_02008dec
#define FillTilemapRange target_02008e20
#define LoadTileResourceAt target_02008fac
#define CopyTilemapRectangle target_0200906c
#define LoadScreenTilemap target_02009380
#define FillTileGrid_02009718 target_02009718
#define FillTilemapSequence target_02009770
#define PushControlAnimationKeyframe target_0200d840
#define MoveSpriteToObjectPos target_0200f144
#define RestartControlAnimation target_0200f274
#define ShowControlWithParams target_02012198
#define DrawTextToBackgroundLayer target_02016fe4
#define InitAndSetField40 target_020176ac
#define LoadMenuScreenResource target_02040c04
#define ResetMenuPanelLayout target_0204263c
#define SetRecordFlagBit target_021dfe10
#define SetEntryDetailPanelCallback target_021e5e4c
#define SetControlCallback_021e65b4 target_021e65b4
#define ResetMenuOptionState target_021e6690
#define DrawTopFiveRankedMenuEntries target_021e78b4
#define SetPairedWidgetVisibility target_021e9b38
#define SetMenuMessageTextIfReady target_021eb284
#define StartMenuZoom target_021eb2c8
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
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_021a0ad0;
extern M2C_UNK target_021a0b34;
extern M2C_UNK target_021a4d24;
extern M2C_UNK target_021a57a6;
extern M2C_UNK target_021cc990;
extern M2C_UNK target_021ed24c;
extern M2C_UNK SceneThunk_InitScene_021ed30c;
extern M2C_UNK Thunk_DeletingDestructMicrogameScene_021ed32c;
extern M2C_UNK target_021ed34c;
extern M2C_UNK target_021ed35c;
extern M2C_UNK target_021ed3ac;
extern M2C_UNK target_021ef7c0;
extern s32 target_021a0a38;
extern s32 target_021a0a6c;
extern s32 target_021a2760;
extern s32 target_021a2bdc;
extern s32 target_021a2be0;
extern s32 target_021a2c04;
extern s32 target_021a2c60;
extern s32 target_021a2c7c;
extern s32 target_021a2cc0;
extern s32 target_021a2cc4;
extern s32 target_021a2d24;
extern s32 target_021f2414;
extern s32 target_021f2420;
extern s32 target_021f257c;
extern s32 target_021f2590;
extern s32 target_021f25a0;
extern s32 target_021f25b0;
extern s32 target_021f25c0;
extern s32 target_021f25d4;
extern s32 target_021f25e8;
extern s32 target_021f25f8;
extern s32 target_021f260c;
extern s32 target_021f261c;
extern s32 target_021f262c;
extern s32 target_021f263c;
extern s32 target_021f264c;
extern s32 target_021f2660;
extern s32 target_021f2678;
extern u32 target_020c0b64;
s32 GetSpriteShapeSizeIndex(s32);
s32 GetBackgroundLayerIndex(s32);
s32 IsMenuStateIdle(void *);
s32 target_0204020c(void *);
s32 IsValidSlotIndex(s32);
s32 RefreshMenuEntryTextTables(void *);
s32 GetMenuBadgeIndex(s32);
s8 * GetMessageString(M2C_UNK *, s32);
u32 SeekControlAnimationToEnd(void *);
u32 target_0203f134(void *, s32, s32, s32, void *, u8, u8, u8);
u32 ShowMenuEntryDetailPanel(void *);
u32 HasNonEmptyShopSlotEntry(s32);
void CopyTilesWithDefault(void *, s32, s32);
void QueueCanvasToVramDmaCopy(void *, s32, s32, s32, s32);
void LoadTwoResources(M2C_UNK *);
void ApplyDisplaySettings(void);
void LoadPaletteData(void *, s32, s32, s32, u32);
void LoadBackgroundDefault(M2C_UNK *, s32, M2C_UNK *, s32);
void LoadBackgroundGraphicsFromHeader(s32);
void DmaCopyGraphicsTiles_020084d0(s32, s32, s32);
void LoadCharacterGraphicsFile(s32, M2C_UNK *, s32, s32);
void ReleaseTileBuffer(void *);
void FillTilemapRange(void *, u16);
void LoadTileResourceAt(void *, s32, void *);
void CopyTilemapRectangle(void *, s32, s32, u32, u32, void *, s32, s32);
void LoadScreenTilemap(void *, M2C_UNK *, s32, s32);
void FillTileGrid_02009718(void *, s32);
void FillTilemapSequence(void *, u32, s32, u16, u32, u32);
void UpdateAnimationTimer(void *);
void PushControlAnimationKeyframe(void *, s32);
void SetControlVisibility(void *, s32);
void SetAnimationActive(void *, s32);
void MoveControlToControl(void *, void *);
void MoveSpriteToObjectPos(void *, void *, u16, s32);
void RestartControlAnimation(void *, u16);
void SetEntryAnimation(void *, s32, s32);
void ShowControlWithParams(void *, s32, s32, s32, u8);
void DrawTextToBackgroundLayer(void *, s32, s32, M2C_UNK *, s32, s32);
void InitAndSetField40(void *, s32);
void LoadMenuBackgroundResources(void *);
void LoadMenuScreenResource(void *);
void LayoutKeyboardTextControls(void *, s32);
void ResetMenuPanelLayout(void *);
void SetMenuMessageTextExpanded(void *, s32);
void SetRecordFlagBit(void *, s32, s32);
void SetEntryDetailPanelCallback(void *, s32);
void SetControlCallback_021e65b4(void *);
void ResetMenuOptionState(void *);
void SetMenuPanelControlsVisibility(void *);
void DrawTopFiveRankedMenuEntries(void *);
void UpdateMenuEntryTabsAndPreview(void *, s32);
void DrawMenuEntryDetails(void *);
void SetPairedWidgetVisibility(void *, u32, s32, s32);
void RefreshMenuEntryAndChildren(void *, void *);
void SetMenuMessageTextIfReady(void *, s32);
void StartMenuZoom(void *, s32, s32, s32);
void SortMenuEntriesByScore(void *, void *, s32);

void RefreshMenuEntryDisplay(void *arg0, s32 arg1, s32 arg2, s32 arg3)
{
  void *temp_r0;
  LayoutKeyboardTextControls(arg0 + 0x12854, 0);
  LoadMenuBackgroundResources(arg0 + 0x12854);
  target_021a2c7c = arg1;
  target_021a2cc0 = arg2;
  target_021a2cc4 = arg3;
  SetMenuPanelControlsVisibility(arg0);
  SetControlVisibility(arg0 + 0x6954, 1);
  SetControlVisibility(arg0 + 0x6B9C, 1);
  SetControlVisibility(arg0 + 0x9064, 1);
  SetControlVisibility(arg0 + 0xFEBC, 1);
  SetControlVisibility(arg0 + 0xFF94, 0);
  SetAnimationActive(arg0 + 0x10104, 0);
  SeekControlAnimationToEnd(arg0 + 0x10104);
  MoveControlToControl(arg0 + 0x7514, (void *) ((target_021a2c7c * 0x170) + (arg0 + 0x6C74)));
  SetEntryAnimation(arg0 + 0x7514, 0, target_021a2c7c);
  MoveControlToControl(arg0 + 0x7684, (void *) (((target_021a2cc0 + 3) * 0x170) + ((s32) (arg0 + 0x6C74))));
  MoveControlToControl(arg0 + 0xADFC, (void *) ((target_021a2cc4 * 0x170) + ((s32) (arg0 + 0x913C))));
  temp_r0 = arg0 + 0x9088;
  *((s16 *) (((u8 *) temp_r0) + 0x14)) = 0;
  *((s16 *) (((u8 *) temp_r0) + 0x16)) = 0;
  UpdateAnimationTimer(temp_r0);
  SortMenuEntriesByScore(arg0, 0, 0);
  loop_1:
  if (RefreshMenuEntryTextTables(arg0) != 0)
  {
    SortMenuEntriesByScore(arg0, 0, 0);
    goto loop_1;
  }

  UpdateMenuEntryTabsAndPreview(arg0, 1);
  RefreshMenuEntryAndChildren(arg0, arg0 + 0x1062C);
  DrawMenuEntryDetails(arg0);
  if (IsMenuStateIdle(&target_021cc990) == 0)
  {
    return;
  }
  SetMenuMessageTextExpanded(arg0 + 0x23E8, (s32) GetMessageString(&target_021a2760, 0x50006));
}
