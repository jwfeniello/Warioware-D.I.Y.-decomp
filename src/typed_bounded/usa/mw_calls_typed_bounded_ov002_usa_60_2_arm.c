/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectMenuCategoryAndRefresh ov002_021e7088_usa_typed_bounded
#define SetMenuEntryAnimationState target_021eb1ec
#define RefreshMenuEntryAndChildren target_021ea6d4
#define RefreshMenuSlotVisibility target_021e72a0
#define SelectFourOptionMenuEntry target_021e7ba8
#define SelectMenuCategory target_021e7d4c
#define SelectSingleMenuOption target_021e7f88
#define RefreshMenuEntryDisplay target_021e812c
#define SetSceneTransitionMode target_021e8fe4
#define OpenRecordTileMenu target_021e907c
#define ConfigureRecordMenuActions target_021e97e8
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

#define LOBYTE(v) (((u8 *)&(v))[0])
#define HIBYTE(v) (((u8 *)&(v))[1])
#define LOWORD(v) (((u16 *)&(v))[0])
#define HIWORD(v) (((u16 *)&(v))[1])
#define LODWORD(v) (((u32 *)&(v))[0])
#define HIDWORD(v) (((u32 *)&(v))[1])
#define SBYTE1(v) (((s8 *)&(v))[1])
#define SBYTE2(v) (((s8 *)&(v))[2])
#define BYTE1(v) (((u8 *)&(v))[1])
#define BYTE2(v) (((u8 *)&(v))[2])
#define BYTE3(v) (((u8 *)&(v))[3])
#define SLOBYTE(v) (((s8 *)&(v))[0])
#define SLOWORD(v) (((s16 *)&(v))[0])
#define __PAIR64__(hi,lo) (((u64)(u32)(hi)<<32)|(u32)(lo))
#define __SPAIR64__(hi,lo) ((s64)__PAIR64__(hi,lo))
#define __PAIR32__(hi,lo) (((u32)(u16)(hi)<<16)|(u16)(lo))
extern u8 target_021a2bdc[];
extern u8 target_021a2be0[];
extern u8 target_021a2c7c[];
extern u8 target_021a2cc0[];
extern u8 target_021a2cc4[];
extern void RefreshMenuSlotVisibility();
extern void SelectFourOptionMenuEntry();
extern void SelectMenuCategory();
extern void SelectSingleMenuOption();
extern void RefreshMenuEntryDisplay();
extern void SetSceneTransitionMode();
extern void OpenRecordTileMenu();
extern void ConfigureRecordMenuActions();
extern void RefreshMenuEntryAndChildren();
extern void SetMenuEntryAnimationState();

void  SelectMenuCategoryAndRefresh(void *a1, unsigned int a2)
{
  switch ( a2 )
  {
    case 1u:
      SelectFourOptionMenuEntry(a1, (*(u32 *)target_021a2bdc), 1);
      RefreshMenuEntryAndChildren(a1, (char *)a1 + 66164);
      break;
    case 2u:
      SetMenuEntryAnimationState(a1, 1, 1);
      SelectMenuCategory(a1, (*(u32 *)target_021a2be0), 1);
      RefreshMenuEntryAndChildren(a1, (char *)a1 + 67116);
      break;
    case 3u:
      SetMenuEntryAnimationState(a1, 1, 1);
      SelectSingleMenuOption(a1, (*(u32 *)target_021a2be0), 1);
      RefreshMenuEntryAndChildren(a1, (char *)a1 + 67116);
      break;
    case 4u:
      RefreshMenuSlotVisibility(a1, 0, 0, 0);
      ConfigureRecordMenuActions(a1, 1, 1);
      RefreshMenuEntryAndChildren(a1, (char *)a1 + 68068);
      break;
    case 5u:
      SetMenuEntryAnimationState(a1, 1, 1);
      RefreshMenuEntryDisplay(a1, (*(u32 *)target_021a2c7c), (*(u32 *)target_021a2cc0), (*(u32 *)target_021a2cc4));
      break;
    case 6u:
      SetMenuEntryAnimationState(a1, 1, 1);
      SetSceneTransitionMode(a1, (*(u32 *)target_021a2c7c));
      break;
    case 7u:
      SetMenuEntryAnimationState(a1, 1, 1);
      OpenRecordTileMenu(a1, (*(u32 *)target_021a2cc4));
      break;
    default:
      return;
  }
}

