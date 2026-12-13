/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define JumpMotionToEnd main_0200d49c_usa_m2c
#define JumpMotionToStart main_0200d480_usa_m2c
#define ClearMotion main_0200d814_usa_m2c
#define DestroyVectorStorage_0200db3c main_0200db3c_usa_m2c
#define DestroyVectorStorage_0200dc54 main_0200dc54_usa_m2c
#define MemClear target_020b68d0
#define OperatorDelete_02002878 target_02002878
#define SeekKeyframeToEnd target_0200d3d8
#define RewindMotion target_0200d4b4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 OperatorDelete_02002878();
 SeekKeyframeToEnd();
 RewindMotion();
 MemClear();

void JumpMotionToEnd(void *arg0) {
    M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) & ~1);
    SeekKeyframeToEnd();
}

void JumpMotionToStart(void *arg0) {
    M2C_FIELD(arg0, u8 *, 8) = (u8) ((M2C_FIELD(arg0, u8 *, 8) & ~1) | 1);
    SeekKeyframeToEnd();
}

void ClearMotion(void *arg0) {
    M2C_UNK sp0;
    s32 temp_r4;

    RewindMotion();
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

