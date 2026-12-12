/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define QueueTransferRecordRequest ov005_021e8218_usa_m2c_sweep_sp2p4_aggregate
#define LoadTransferRecordArchive target_0202b44c
#define ShowTransferSelectionPreview target_021fae40
#define QueueTransferChannelRequest target_021ff5e0
#define CheckTransferDoneAndFlag target_021fffb4
#define NormalizeTransferMode target_0220247c
#define IsTransferWidgetActive target_02202b54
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
M2C_UNK LoadTransferRecordArchive();
M2C_UNK ShowTransferSelectionPreview();
M2C_UNK QueueTransferChannelRequest();
extern M2C_UNK target_021a2d24;
extern M2C_UNK target_021c5d28;
extern M2C_UNK target_02204fa0;
s32 CheckTransferDoneAndFlag();
s32 NormalizeTransferMode();
s32 IsTransferWidgetActive();

void QueueTransferRecordRequest(void *arg0) {
    M2C_UNK var_r1;
    M2C_UNK var_r3;

    if (CheckTransferDoneAndFlag() != 0) {
        return;
    }
    if (IsTransferWidgetActive(arg0) == 0) {
        return;
    }
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x28E7C), s32 *, 0x10) != 3) {
        return;
    }
    LoadTransferRecordArchive(&target_021a2d24, NormalizeTransferMode(M2C_FIELD(arg0, s32 *, 0x25B8)));
    QueueTransferChannelRequest(arg0, 0, &target_021c5d28, 0x5B00);
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0xe80);
    if (M2C_FIELD(arg0, u8 *, 0x25A1) != 0) {
        var_r1 = 5;
    } else {
        var_r1 = 6;
    }
    if (M2C_FIELD(arg0, s32 *, 0x25C4) != 0) {
        var_r3 = 1;
    } else {
        var_r3 = 0;
    }
    ShowTransferSelectionPreview(arg0, var_r1, 1, var_r3);
    M2C_FIELD(arg0, s8 *, 0x261C) = 0;
    M2C_FIELD(arg0, s32 *, 0x2614) = 0x5B00;
}

