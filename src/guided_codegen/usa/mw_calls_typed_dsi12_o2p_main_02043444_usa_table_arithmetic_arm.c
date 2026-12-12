/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyTileRowsAndClearPadding main_02043444_usa_table_arithmetic
#define MemCopy32 target_020955c4
#define MemFill32 target_02095568
#define GetUtf8SequenceLength target_020011ec
#define GetBackgroundLayerIndex target_02009c9c
#define _s32_div_f target_020b3f68
#define GetEntryTextChar target_0202a6a0
#define GetRecordBarChartValue target_02042d84
#define InitSoundHandle target_02005b54
#define ConstructImageBuffer target_01ff81c4
#define CopyTilesWithDefault target_01ff87cc
#define ConstructSceneControlBase target_02008c18
#define FillTilemapSequence target_02009770
#define InitTextStringBuffer target_0200c034
#define StartWidgetMotionDefault target_0200d75c
#define UpdateAnimationTimer target_0200d814
#define DrawOrientedText target_020175e4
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
extern M2C_UNK target_020b8056;
extern M2C_UNK target_020b8062;
extern M2C_UNK target_020b806e;
extern M2C_UNK target_020b8080;
extern M2C_UNK target_020b808c;
extern M2C_UNK target_020b8092;
extern M2C_UNK target_020b80b0;
extern M2C_UNK target_020b80bc;
extern M2C_UNK target_020b80d0;
extern M2C_UNK target_020c1ff8;
extern M2C_UNK target_021a0ad0;
s32 GetUtf8SequenceLength(u8 *);
s32 GetBackgroundLayerIndex(s32);
s32 _s32_div_f(s32, s32);
u16 GetEntryTextChar(M2C_UNK *, s32, s32);
u32 GetRecordBarChartValue(void *, s32, s32, s32, s32, s32);
void * InitSoundHandle(void *);
void ConstructImageBuffer(void *);
void CopyTilesWithDefault(void *, s32, s32);
void ConstructSceneControlBase(void *);
void FillTilemapSequence(void *, u32, s32, u16, u32, u32);
void InitTextStringBuffer(void *);
void StartWidgetMotionDefault(s16, u8, s32, s32, s32, s32);
void UpdateAnimationTimer(void *);
void DrawOrientedText(void *, s32, s32, s32, s32, M2C_UNK *);
void MemFill32(s32, void *, u32);
void MemCopy32(u32 *, s32, u32);

void CopyTileRowsAndClearPadding(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u8 arg5, s32 arg6, u8 arg7) {
    s32 temp_r0;
    s32 temp_r4;

    if ((u32) arg7 > 3U) {
        MemCopy32((u32 *)((arg1 + arg6) - 0x20), arg0 + arg4, 0x20U);
    }
    temp_r4 = arg0 + arg3;
    MemCopy32((u32 *)(arg1 + arg6), temp_r4, 0x20U);
    temp_r0 = arg7 % 8;
    if (temp_r0 <= 0) {
        return;
    }
    MemFill32(0, (void *)(temp_r4 + 0x20), (8 - temp_r0) << 5);
}
