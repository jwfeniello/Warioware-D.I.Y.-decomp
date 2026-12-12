/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowMenuEntryDetailPanel ov002_021e96a8_usa_point_update
#define SetEntryDetailPanelCallback target_021e5e4c
#define SetControlVisibility target_0200ea20
#define RestartControlAnimation target_0200f274
#define ResetMenuPanelLayout target_0204263c
#define SetControlCallback_021e65b4 target_021e65b4
#define Thunk_DeletingDestructMicrogameScene_021ed2dc target_021ed2dc
#define SceneThunk_InitScene_021ed30c target_021ed30c
#define Thunk_DeletingDestructMicrogameScene_021ed32c target_021ed32c
#define GetBackgroundLayerIndex target_02009c9c_a3
#define GetMenuBadgeIndex target_021ec6dc_a2
#define GetSpriteShapeSizeIndex target_02007eb0
#define IsMenuStateIdle target_02034e88
#define IsValidSlotIndex target_021de4e0
#define GetRankedMenuRecord target_021eb42c
#define RefreshMenuEntryTextTables target_021eb9d4
#define GetMessageString target_0200c3cc_a4
#define HasNonEmptyShopSlotEntry target_021e97a4_a2
#define SeekControlAnimationToEnd target_0200e360
#define ApplyDisplaySettings target_02003e9c_a1
#define LoadTileResourceAt target_02008fac_a4
#define UpdateAnimationTimer target_0200d814_a2
#define PushControlAnimationKeyframe target_0200d840_a3
#define SetAnimationActive target_0200ee2c_a4
#define MoveControlToControl target_0200ef78_a3
#define InitAndSetField40 target_020176ac_a3
#define SetMenuMessageTextExpanded target_02043ae4_a3
#define ResetMenuOptionState target_021e6690_a2
#define SetMenuPanelControlsVisibility target_021e751c_a2
#define DrawTopFiveRankedMenuEntries target_021e78b4_a3
#define DrawMenuEntryNumberSprites target_021e8bb0_a6
#define SetPairedWidgetVisibility target_021e9b38_a3
#define CopyTilesWithDefault target_01ff87cc
#define QueueCanvasToVramDmaCopy target_01ff87fc
#define GetDateTimeFields target_0200131c
#define LoadTwoResources target_0200136c
#define LoadPaletteData target_02007a08
#define LoadBackgroundDefault target_02007f08
#define LoadBackgroundGraphicsFromHeader target_02008154
#define DmaCopyGraphicsTiles_020084d0 target_020084d0
#define LoadCharacterGraphicsFile target_020088e0
#define ReleaseTileBuffer target_02008dec
#define FillTilemapRange target_02008e20
#define CopyTilemapRectangle target_0200906c
#define LoadScreenTilemap target_02009380
#define FillTileGrid_02009718 target_02009718
#define FillTilemapSequence target_02009770
#define MoveSpriteToObjectPos target_0200f144
#define SetEntryAnimation target_02011960
#define ShowControlWithParams target_02012198
#define DrawTextToBackgroundLayer target_02016fe4
#define LoadMenuBackgroundResources target_02040bd0
#define LoadMenuScreenResource target_02040c04
#define LayoutKeyboardTextControls target_020422a8
#define SetMenuControlsVisibility target_020463c0
#define SetRecordFlagBit target_021dfe10
#define ShowPendingMenuNotification target_021e77a8
#define UpdateMenuEntryTabsAndPreview target_021e832c
#define DrawMenuEntryDetails target_021e8550
#define LookupAndDrawResource target_021e8b3c
#define DrawRankedMenuRecord target_021e8d14
#define RefreshMenuEntryAndChildren target_021ea6d4
#define SetMenuMessageTextIfReady target_021eb284
#define StartMenuZoom target_021eb2c8
#define SortMenuEntriesByScore target_021eb5e4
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
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021cc990;
extern M2C_UNK target_021ed24c;
extern M2C_UNK Thunk_DeletingDestructMicrogameScene_021ed2dc;
extern M2C_UNK target_021ed2e8;
extern M2C_UNK target_021ed2f4;
extern M2C_UNK target_021ed300;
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
extern s32 target_021ed2d0;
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
s32  GetBackgroundLayerIndex(s32, s32, s32);
s32  GetMenuBadgeIndex(s32, s32);
s32 GetSpriteShapeSizeIndex(s32);
s32 target_02009c9c(s32);
s32 IsMenuStateIdle(void *);
s32 target_0204020c(void *);
s32 IsValidSlotIndex(s32);
s32 GetRankedMenuRecord(void *, s32, s32, s32);
s32 RefreshMenuEntryTextTables(void *);
s8 *  GetMessageString(M2C_UNK *, s32, s32, s32);
s8 * target_0200c3cc(M2C_UNK *, s32);
u32  HasNonEmptyShopSlotEntry(s32, s32);
u32 SeekControlAnimationToEnd(void *);
u32 target_0203f134(void *, s32, s32, s32, void *, u8, u8, u8);
u32 target_021e96a8(void *);
void  ApplyDisplaySettings(s32);
void  LoadTileResourceAt(void *, s32, void *, s32);
void  UpdateAnimationTimer(void *, s32);
void  PushControlAnimationKeyframe(void *, s32, s32);
void  target_0200ea20_a3(void *, s32, s32);
void  target_0200ea20_a4(void *, s32, s32, s32);
void  target_0200ea20_a6(void *, s32, s32, s32, s32, s32);
void  SetAnimationActive(void *, s32, s32, s32);
void  MoveControlToControl(void *, void *, s32);
void  target_0200ef78_a4(void *, void *, s32, s32);
void  InitAndSetField40(void *, s32, s32);
void  target_020176ac_a4(void *, s32, s32, s32);
void  SetMenuMessageTextExpanded(void *, s32, s32);
void  ResetMenuOptionState(void *, s32);
void  SetMenuPanelControlsVisibility(void *, s32);
void  DrawTopFiveRankedMenuEntries(void *, s32, s32);
void  DrawMenuEntryNumberSprites(void *, void *, void *, void *, void *, s32);
void  SetPairedWidgetVisibility(void *, u32, s32);
void CopyTilesWithDefault(void *, s32, s32);
void QueueCanvasToVramDmaCopy(void *, s32, s32, s32, s32);
void GetDateTimeFields(s32, s32 *, s32 *, s32 *, s32 *);
void LoadTwoResources(M2C_UNK *);
void LoadPaletteData(void *, s32, s32, s32, u32);
void LoadBackgroundDefault(M2C_UNK *, s32, M2C_UNK *, s32);
void LoadBackgroundGraphicsFromHeader(s32);
void DmaCopyGraphicsTiles_020084d0(s32, s32, s32);
void LoadCharacterGraphicsFile(s32, M2C_UNK *, s32, s32);
void ReleaseTileBuffer(void *);
void FillTilemapRange(void *, u16);
void target_02008fac(void *, s32, void *);
void CopyTilemapRectangle(void *, s32, s32, u32, u32, void *, s32, s32);
void LoadScreenTilemap(void *, M2C_UNK *, s32, s32);
void FillTileGrid_02009718(void *, s32);
void FillTilemapSequence(void *, u32, s32, u16, u32, u32);
void SetControlVisibility(void *, s32);
void target_0200ee2c(void *, s32);
void MoveSpriteToObjectPos(void *, void *, u16, s32);
void RestartControlAnimation(void *, u16);
void SetEntryAnimation(void *, s32, s32);
void ShowControlWithParams(void *, s32, s32, s32, u8);
void DrawTextToBackgroundLayer(void *, s32, s32, M2C_UNK *, s32, s32);
void target_020176ac(void *, s32);
void LoadMenuBackgroundResources(void *);
void LoadMenuScreenResource(void *);
void LayoutKeyboardTextControls(void *, s32);
void ResetMenuPanelLayout(void *);
void SetMenuControlsVisibility(void *, s8, s16, s16);
void SetRecordFlagBit(void *, s32, s32);
void SetEntryDetailPanelCallback(void *, s32);
void SetControlCallback_021e65b4(void *);
void target_021e751c(void *);
void ShowPendingMenuNotification(void *);
void UpdateMenuEntryTabsAndPreview(void *, s32);
void DrawMenuEntryDetails(void *);
void LookupAndDrawResource(void *, u16, void *, M2C_UNK *);
void DrawRankedMenuRecord(void *);
void RefreshMenuEntryAndChildren(void *, void *);
void SetMenuMessageTextIfReady(void *, s32);
void StartMenuZoom(void *, s32, s32, s32);
void SortMenuEntriesByScore(void *, void *, s32);

void ShowMenuEntryDetailPanel(void *arg0) {
    M2C_UNK outgoing_4;
    M2C_UNK outgoing_0;
    s32 temp_r1;

    if (((s32) target_021a2cc4 >= 0) && ((s32) target_021a2cc4 < 0x16)) {
        if (((u32) (VOL_FIELD(arg0, u8 *, 0x2DC52) << 0x18) >> 0x1F) == 0) {
            SetControlCallback_021e65b4(arg0);
        } else {
            SetEntryDetailPanelCallback(arg0, 1);
            RestartControlAnimation(arg0 + 0xAF6C, 1U);
            {
                struct Point { s32 x, y; } point;
                point.x = VOL_FIELD(&target_021ef7c0, s32 *, 0x48);
                point.y = VOL_FIELD(&target_021ef7c0, s32 *, 0x4C) - 0x70;
                *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0xB020)) = point;
            }
        }
        ResetMenuPanelLayout(arg0 + 0x170E8);
        SetControlVisibility(arg0 + 0x161B0, 0);
        return;
    }
    if (((u32) (VOL_FIELD(arg0, u8 *, 0x2DC52) << 0x18) >> 0x1F) != 0) {
        SetEntryDetailPanelCallback(arg0, 0);
    }
}
