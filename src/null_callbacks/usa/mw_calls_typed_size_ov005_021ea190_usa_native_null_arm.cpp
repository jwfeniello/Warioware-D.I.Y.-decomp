/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CancelTransferPromptAndRefreshList ov005_021ea190_usa_native_null
#define HideTransferPromptControls target_020387d4
#define ConfigureTransferSceneLayers target_021fa5b0
#define SetTransferPromptCallback target_021fc004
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
extern "C" s32 HideTransferPromptControls(...);
extern "C" s32 ConfigureTransferSceneLayers(...);
extern "C" s32 SetTransferPromptCallback(...);
extern "C" s32 target_021fcbf4(...);

extern "C" void CancelTransferPromptAndRefreshList(void *arg0) {
    HideTransferPromptControls(arg0);
    SetTransferPromptCallback(arg0, 0, static_cast<Callback>(0));
    ConfigureTransferSceneLayers(arg0, 1);
    target_021fcbf4(arg0, 0U, 1, M2C_FIELD(arg0, s32 *, 0x25B8), -1);
}

