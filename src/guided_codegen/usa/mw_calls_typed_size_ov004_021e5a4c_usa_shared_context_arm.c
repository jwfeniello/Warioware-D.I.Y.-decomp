/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetupMenuSlotSprite ov004_021e5a4c_usa_shared_context
#define GetSpriteShapeSizeIndex target_02007eb0
#define SetupSpriteWithResource target_02007a40
#define CountMenuStorageEntries target_0202a29c
#define HasStorageNotification target_0202a328
#define GetMessageString target_0200c3cc
#define ActivateButtonAndPlaySound target_02037bd4
#define SetMenuMessageTextExpanded target_02043ae4
#define InitMenuScene target_021dfe7c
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
#define M2C_FIELD(base, pointer_type, offset)                                  \
  (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
  return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
  return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) { return (u32)(((u64)a * b) >> 32); }
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_021a0a6c;
extern M2C_UNK target_021a2cd4;
extern s32 target_021a2760;
extern s32 target_021a2d24;
extern u8 target_021a2b5c;
extern u8 target_021a2b5d;
extern u8 target_021a2b62;
extern u8 target_021a2b73;
s32 GetSpriteShapeSizeIndex(s32);
s32 CountMenuStorageEntries(M2C_UNK *, s32);
s32 HasStorageNotification(void *);
s8 *GetMessageString(M2C_UNK *, s32);
void SetupSpriteWithResource(void *, s32, void *, s32, s32);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);
void SetMenuMessageTextExpanded(void *, s32);
void InitMenuScene(void *);

void SetupMenuSlotSprite(void *arg0, s32 arg1, s16 arg2) {
  M2C_UNK *context = &target_021a0a6c;

  s32 temp_r5;

  temp_r5 = (s32)((arg2 + ((u32)(arg2 >> 2) >> 0x1D)) << 0xD) >> 0x10;
  switch (temp_r5) {
  default:
    break;
  case 0:
    SetupSpriteWithResource(
        (void *)((0xC * GetSpriteShapeSizeIndex(0x24)) + (s32) & (*context)), 0xA0,
        arg0 + 0x313C, temp_r5 << 5, 0x20);
    break;
  case 1:
    SetupSpriteWithResource(
        (void *)((0xC * GetSpriteShapeSizeIndex(0x24)) + (s32) & (*context)), 0xA0,
        arg0 + 0x313C, temp_r5 << 5, 0x20);
    break;
  case 2:
    SetupSpriteWithResource(
        (void *)((0xC * GetSpriteShapeSizeIndex(0x24)) + (s32) & (*context)), 0xA0,
        arg0 + 0x313C, temp_r5 << 5, 0x20);
    break;
  case 3:
    SetupSpriteWithResource(
        (void *)((0xC * GetSpriteShapeSizeIndex(0x24)) + (s32) & (*context)), 0xA0,
        arg0 + 0x313C, temp_r5 << 5, 0x20);
    break;
  }
  if (arg1 != 6) {
    return;
  }
  switch (temp_r5) {
  case 0:
    SetupSpriteWithResource(
        (void *)((0xC * GetSpriteShapeSizeIndex(0x14)) + (s32) & (*context)), 0x40,
        arg0 + 0x3148, temp_r5 << 5, 0x20);
    return;
  case 1:
    SetupSpriteWithResource(
        (void *)((0xC * GetSpriteShapeSizeIndex(0x14)) + (s32) & (*context)), 0x40,
        arg0 + 0x3148, temp_r5 << 5, 0x20);
    return;
  case 2:
    SetupSpriteWithResource(
        (void *)((0xC * GetSpriteShapeSizeIndex(0x14)) + (s32) & (*context)), 0x40,
        arg0 + 0x3148, temp_r5 << 5, 0x20);
    return;
  case 3:
    SetupSpriteWithResource(
        (void *)((0xC * GetSpriteShapeSizeIndex(0x14)) + (s32) & (*context)), 0x40,
        arg0 + 0x3148, temp_r5 << 5, 0x20);
    return;
  default:
    return;
  }
}
