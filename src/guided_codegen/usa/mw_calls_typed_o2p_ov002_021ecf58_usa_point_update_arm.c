/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowMenuScreenAndReleaseWidgets ov002_021ecf58_usa_point_update
#define ShowControlWithParams target_02012198
#define ReleaseWidgetBuffers target_0203b2e8
#define SetMenuDisplayStateAndZoom target_021e66e0
#define LoadMenuScreenBackgrounds target_021e69a8
#define SelectMenuCategoryAndRefresh target_021e7088
#define ClearSaveRecordIfEnabled target_0202878c
#define IsValidArchiveHeader target_0202da58
#define IsMenuStateIdle target_02034e88
#define IsSaveRecordMatchDefault target_02040060
#define IsValidSlotIndex target_021de4e0
#define CanUseSelectedMenuEntry target_021ec65c
#define IsCurrentEntryFlagSet target_021ec6a8
#define GetMenuBadgeIndex target_021ec6dc
#define RollRecordRatingBonus target_021f26e0
#define GetMessageString target_0200c3cc
#define SeekControlAnimationToEnd target_0200e360
#define GetLatestDate target_0202d3c4
#define ShowMenuEntryDetailPanel target_021e96a8
#define HasNonEmptyShopSlotEntry target_021e97a4
#define _s32_div_f target_020b3f68
#define RuntimeU32Div target_020b4174
#define GetMenuEntryStatus target_0202a48c
#define GetDateTimeFields target_0200131c
#define SetControlVisibility target_0200ea20
#define SetAnimationActive target_0200ee2c
#define SetAnimationCallback target_0200ee5c
#define MoveSpriteToObjectPos target_0200f144
#define SetWidgetPositionX target_0200f5e0
#define SetWidgetPositionY target_0200f610
#define SetControlOffsetYAndRefresh target_0200f67c
#define SetWidgetListVisibility target_020116a4
#define SetEntryAnimation target_02011960
#define InitAndSetField40 target_020176ac
#define SetMenuEntryStatus target_0202a478
#define SetDailyRecordEntry target_0202a688
#define LoadValidatedArchiveRecordB target_0202bddc
#define ActivateButtonAndPlaySound target_02037bd4
#define LayoutKeyboardTextControls target_020422a8
#define MemClear target_020b68d0
#define SetRecordFlagBit target_021dfe10
#define ShowSelectedMenuMessage target_021e2c58
#define RefreshRecordMenuActions target_021e2e2c
#define SetSelectedEntryPanelCallback target_021e5c04
#define SetControlCallback_021e6574 target_021e6574
#define AnimateEntryScoreWidget target_021e65f4
#define SetMenuPanelControlsVisibility target_021e751c
#define InitMenuButtonFromLayout target_021e9a6c
#define ResetWidgetCallbacks target_021e9ab0
#define SetMenuActionButtons target_021e9c2c
#define SetMenuSecondaryActionButtons target_021e9fe4
#define RefreshMenuEntryAndChildren target_021ea6d4
#define ClampInt_021eaaec target_021eaaec
#define DisplayMenuNumber target_021eb0c8
#define SetMenuEntryAnimationState target_021eb1ec
#define CopySelectionEntry target_021eb97c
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

typedef unsigned int uint;
typedef unsigned char byte;
typedef unsigned char uchar;
typedef unsigned short ushort;
typedef unsigned long ulong;
typedef signed char sbyte;
typedef int bool;
typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined4;
typedef unsigned long long undefined8;
typedef unsigned long long ulonglong;
typedef long long longlong;
typedef int code();
#define true 1
#define false 0
#define CARRY4(a,b) ((u32)(a) > ~(u32)(b))
#define SBORROW4(a,b) (((((u32)(a)^(u32)(b))&((u32)(a)- (u32)(b)^(u32)(a)))>>31)!=0)
#define SCARRY4(a,b) (((((u32)(a)^(u32)(b))^0xffffffffu)&((u32)(a)+(u32)(b)^(u32)(a)))>>31)
#define CONCAT11(a,b) (((u16)(u8)(a)<<8)|(u8)(b))
#define CONCAT22(a,b) (((u32)(u16)(a)<<16)|(u16)(b))
#define CONCAT44(a,b) (((u64)(u32)(a)<<32)|(u32)(b))
#define CONCAT12(a,b) (((u32)(u8)(a)<<16)|(u16)(b))
#define CONCAT13(a,b) (((u32)(u8)(a)<<24)|((u32)(b)&0xffffff))
#define CONCAT14(a,b) (((u64)(u8)(a)<<32)|(u32)(b))
#define SUB42(a,n) ((u16)((u32)(a)>>(8*(n))))
extern s32 ClearSaveRecordIfEnabled();
extern s32 IsValidArchiveHeader();
extern s32 IsMenuStateIdle();
extern s32 IsSaveRecordMatchDefault();
extern s32 IsValidSlotIndex();
extern s32 CanUseSelectedMenuEntry();
extern s32 IsCurrentEntryFlagSet();
extern s32 GetMenuBadgeIndex();
extern s32 RollRecordRatingBonus();
extern s8 * GetMessageString();
extern u32 SeekControlAnimationToEnd();
extern u32 GetLatestDate();
extern u32 ShowMenuEntryDetailPanel();
extern u32 HasNonEmptyShopSlotEntry();
extern u64 _s32_div_f();
extern u64 RuntimeU32Div();
extern u8 GetMenuEntryStatus();
extern u8 target_020c0b64[];
extern u8 target_021a2760[];
extern u8 target_021a2b67[];
extern u8 target_021a2be0[];
extern u8 target_021a2c04[];
extern u8 target_021a2c60[];
extern u8 target_021a2cc4[];
extern u8 target_021a2d24[];
extern u8 target_021a5850[];
extern u8 target_021a5978[];
extern u8 target_021a59d0[];
extern u8 target_021a5d24[];
extern u8 target_021cad24[];
extern u8 target_021cc990[];
extern u8 target_021ed3bc[];
extern u8 target_021ed3d4[];
extern u8 target_021ef7c0[];
extern void GetDateTimeFields();
extern void SetControlVisibility();
extern void SetAnimationActive();
extern void SetAnimationCallback();
extern void MoveSpriteToObjectPos();
extern void SetWidgetPositionX();
extern void SetWidgetPositionY();
extern void SetControlOffsetYAndRefresh();
extern void SetWidgetListVisibility();
extern void SetEntryAnimation();
extern void ShowControlWithParams();
extern void InitAndSetField40();
extern void SetMenuEntryStatus();
extern void SetDailyRecordEntry();
extern void LoadValidatedArchiveRecordB();
extern void ActivateButtonAndPlaySound();
extern void ReleaseWidgetBuffers();
extern void LayoutKeyboardTextControls();
extern void MemClear();
extern void SetRecordFlagBit();
extern void ShowSelectedMenuMessage();
extern void RefreshRecordMenuActions();
extern void SetSelectedEntryPanelCallback();
extern void SetControlCallback_021e6574();
extern void AnimateEntryScoreWidget();
extern void SetMenuDisplayStateAndZoom();
extern void LoadMenuScreenBackgrounds();
extern void SelectMenuCategoryAndRefresh();
extern void SetMenuPanelControlsVisibility();
extern void InitMenuButtonFromLayout();
extern void ResetWidgetCallbacks();
extern void SetMenuActionButtons();
extern void SetMenuSecondaryActionButtons();
extern void RefreshMenuEntryAndChildren();
extern void ClampInt_021eaaec();
extern void DisplayMenuNumber();
extern void SetMenuEntryAnimationState();
extern void CopySelectionEntry();

void ShowMenuScreenAndReleaseWidgets(undefined *arg0)

{
  int iVar1;
  
  ReleaseWidgetBuffers(arg0 + 0x225e4);
  SetMenuDisplayStateAndZoom(arg0,(*(u32 *)target_020c0b64),0,1);
  LoadMenuScreenBackgrounds(arg0,(*(u32 *)target_020c0b64),0,1);
  SelectMenuCategoryAndRefresh(arg0,(*(u32 *)target_020c0b64));
  ShowControlWithParams(arg0 + 0x2208c,1,0x10,1,'\x01');
  {
      struct Point { int x,y; } point;
      point.x = (*(u32 *)(target_021ef7c0+0x98));
      point.y = ((*(s32 *)(target_021ef7c0+0x9c))) + -0x70;
      *(struct Point *)&(*(undefined4 *)(arg0 + 0x22140)) = point;
  }
  arg0[0x2dc53] = arg0[0x2dc53] & ~0x4u;
  return;
}
