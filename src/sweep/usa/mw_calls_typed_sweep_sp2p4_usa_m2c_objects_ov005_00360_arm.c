/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartTransferPromptAnim5840 ov005_021eef4c_usa_m2c_objects_sweep_sp2p4_args
#define StartTransferRecordPromptAnimation ov005_021ef838_usa_m2c_objects_sweep_sp2p4_args
#define SetTransferPanelCallback target_021fbcd8
#define StartTransferPromptAnimation target_02202800
#define LoadTransferRecordData target_02202a90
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
M2C_UNK SetTransferPanelCallback();
M2C_UNK StartTransferPromptAnimation();
M2C_UNK LoadTransferRecordData();
extern M2C_UNK target_02205840;
extern M2C_UNK target_02206278;
extern M2C_UNK target_02206280;
extern M2C_UNK target_02206340;
extern s32 target_021a2b80;

void StartTransferPromptAnim5840(void *arg0) {
    SetTransferPanelCallback(arg0, M2C_FIELD(&target_02205840, const Copy2 *, 0x0), 0);
    StartTransferPromptAnimation(arg0, M2C_FIELD(&target_02206340, const Copy2 *, 0x0));
}

void StartTransferRecordPromptAnimation(void *arg0) {
    LoadTransferRecordData(arg0, target_021a2b80, 1);
    SetTransferPanelCallback(arg0, M2C_FIELD(&target_02206280, const Copy2 *, 0x0), 0);
    StartTransferPromptAnimation(arg0, M2C_FIELD(&target_02206278, const Copy2 *, 0x0));
}

