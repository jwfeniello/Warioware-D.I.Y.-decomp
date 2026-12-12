/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearFlagAndRefresh_0200d49c main_0200d49c_usa_m2c
#define SetFlagAndRefresh_0200d480 main_0200d480_usa_m2c
#define UpdateAnimationTimer main_0200d814_usa_m2c
#define DestroyVectorStorage_0200db3c main_0200db3c_usa_m2c
#define DestroyVectorStorage_0200dc54 main_0200dc54_usa_m2c
#define MemClear target_020b68d0
#define OperatorDelete_02002878 target_02002878
#define SeekKeyframeToEnd target_0200d3d8
#define ResetAnimationTimer_0200d4b4 target_0200d4b4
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


 OperatorDelete_02002878();
 SeekKeyframeToEnd();
 ResetAnimationTimer_0200d4b4();
 MemClear();

void ClearFlagAndRefresh_0200d49c(void *arg0) {
    M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) & ~1);
    SeekKeyframeToEnd();
}

void SetFlagAndRefresh_0200d480(void *arg0) {
    M2C_FIELD(arg0, u8 *, 8) = (u8) ((M2C_FIELD(arg0, u8 *, 8) & ~1) | 1);
    SeekKeyframeToEnd();
}

void UpdateAnimationTimer(void *arg0) {
    M2C_UNK sp0;
    s32 temp_r4;

    ResetAnimationTimer_0200d4b4();
    temp_r4 = M2C_FIELD(arg0, s32 *, 0x24);
    MemClear(&sp0, 1);
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) - temp_r4);
}

void * DestroyVectorStorage_0200db3c(void *arg0) {
    M2C_UNK sp0;
    s32 temp_r4;

    if (M2C_FIELD(arg0, s32 *, 0) != 0) {
        temp_r4 = M2C_FIELD(arg0, s32 *, 4);
        MemClear(&sp0, 1);
        M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) - temp_r4);
        OperatorDelete_02002878(M2C_FIELD(arg0, s32 *, 0));
    }
    return arg0;
}

void * DestroyVectorStorage_0200dc54(void *arg0) {
    M2C_UNK sp0;
    s32 temp_r4;

    if (M2C_FIELD(arg0, s32 *, 0) != 0) {
        temp_r4 = M2C_FIELD(arg0, s32 *, 4);
        MemClear(&sp0, 1);
        M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) - temp_r4);
        OperatorDelete_02002878(M2C_FIELD(arg0, s32 *, 0));
    }
    return arg0;
}

