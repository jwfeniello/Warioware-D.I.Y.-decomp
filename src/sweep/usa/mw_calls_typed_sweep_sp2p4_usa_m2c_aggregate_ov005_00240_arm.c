/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AdvanceIfTransferContextReady ov005_021eaaa0_usa_m2c_sweep_sp2p4_aggregate
#define StartTransferRequestIfAvailable ov005_021eac0c_usa_m2c_sweep_sp2p4_aggregate
#define RequestTransferCommandOrFlag ov005_021eac70_usa_m2c_sweep_sp2p4_aggregate
#define RequestTransferRecordsAndSetCallback ov005_021eb1cc_usa_m2c_sweep_sp2p4_aggregate
#define GetTransferContext_020263b8 target_020263b8
#define RequestWithFlag target_02026764
#define Transfer_Call02022294 target_020266e4
#define Transfer_GetWord31E8 target_02026780
#define Transfer_Call02022360 target_020267d0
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
typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;
M2C_UNK RequestWithFlag();
extern M2C_UNK target_02203ae0;
extern M2C_UNK target_02203b10;
extern M2C_UNK target_02203b18;
extern M2C_UNK target_02204fa0;
extern M2C_UNK target_022082b0;
extern void *target_021a2b90;
s32 GetTransferContext_020263b8();
s32 Transfer_Call02022294();
s32 Transfer_GetWord31E8();
s32 Transfer_Call02022360();

void AdvanceIfTransferContextReady(void *arg0) {
    s32 var_r0;

    if (Transfer_Call02022360(GetTransferContext_020263b8(), 0) == 0) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    if (var_r0 != 0) {
        return;
    }
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0xbd8);
}

void StartTransferRequestIfAvailable(void *arg0) {
    s32 var_r0;

    if (Transfer_Call02022294(GetTransferContext_020263b8(), 1) == 0) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    if (var_r0 != 0) {
        return;
    }
    RequestWithFlag(GetTransferContext_020263b8(), &target_02203b18, &target_022082b0, &target_022082b0);
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0xbc8);
}

void RequestTransferCommandOrFlag(void *arg0) {
    s32 temp_r5;

    temp_r5 = GetTransferContext_020263b8();
    if (Transfer_GetWord31E8() != 0) {
        M2C_FIELD(target_021a2b90, s8 *, 0x1041) = 1;
        M2C_FIELD(target_021a2b90, s8 *, 0x1042) = 1;
    } else {
        RequestWithFlag(temp_r5, &target_02203b10, &target_022082b0, &target_022082b0);
    }
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0x4b0);
}

void RequestTransferRecordsAndSetCallback(void *arg0) {
    RequestWithFlag(GetTransferContext_020263b8(), &target_02203ae0, &target_022082b0, &target_022082b0);
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0x58);
}

