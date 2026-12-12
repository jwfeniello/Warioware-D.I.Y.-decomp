/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshMenuCategorySlots ov002_021e5704_usa_native_null
#define QueueCanvasToVramDmaCopy target_01ff87fc
#define LoadTileResourceAt target_02008fac
#define ComputeWidgetAbsoluteBounds target_021e5650
#define InitializeMenuSlotDisplay target_021e5b10
#define SelectMenuCategory target_021e7d4c
#define SelectSingleMenuOption target_021e7f88
#define RefreshMenuEntryAndChildren target_021ea6d4
#define SetMenuEntryAnimationState target_021eb1ec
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

class CallbackOwner;
typedef void (CallbackOwner::*Callback)();
extern "C" M2C_UNK target_020c94f4;
extern "C" M2C_UNK target_021a0af8;
extern "C" M2C_UNK target_021a0b0c;
extern "C" s32 QueueCanvasToVramDmaCopy(...);
extern "C" s32 LoadTileResourceAt(...);
extern "C" s32 target_021a2bdc;
extern "C" s32 ComputeWidgetAbsoluteBounds(...);
extern "C" s32 InitializeMenuSlotDisplay(...);
extern "C" s32 SelectMenuCategory(...);
extern "C" s32 SelectSingleMenuOption(...);
extern "C" s32 RefreshMenuEntryAndChildren(...);
extern "C" s32 SetMenuEntryAnimationState(...);

extern "C" void RefreshMenuCategorySlots(void *arg0, void *arg1) {
    ComputeWidgetAbsoluteBounds(arg0, (s32) arg1);
    M2C_FIELD(&target_020c94f4, s32 *, 0xAC) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0xB0) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x8C) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x90) = 0;
    LoadTileResourceAt(&target_021a0af8, 0, &target_021a0b0c);
    QueueCanvasToVramDmaCopy((void *) ((target_021a2bdc * 0x28) + (s32) (((u8 *)arg0) + 0x2598)), 0x16, 0, 0, 0x4000);
    M2C_FIELD(arg1, Callback *, 0x5C) = 0;
    M2C_FIELD(arg1, Callback *, 0xA4) = 0;
    M2C_FIELD(arg1, Callback *, 0xB4) = 0;
    if (target_021a2bdc != 3) {
        SelectMenuCategory(arg0, 0, 1);
    } else {
        SelectSingleMenuOption(arg0, 0, 1);
    }
    RefreshMenuEntryAndChildren(arg0, (s32) (((u8 *)arg0) + 0x1062C));
    SetMenuEntryAnimationState((s32) arg0, 1, 0);
    InitializeMenuSlotDisplay(arg0);
    M2C_FIELD(arg0, u8 *, 0x58) = (u8) (M2C_FIELD(arg0, u8 *, 0x58) & ~0x80);
}

