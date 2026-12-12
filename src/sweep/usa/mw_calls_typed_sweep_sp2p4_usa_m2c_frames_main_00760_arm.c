/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearChannelRecordsForBoth main_0201ba70_usa_m2c_sweep_sp2p4_frame_18
#define EnqueueChannelRecordsForMask main_0201bac4_usa_m2c_sweep_sp2p4_frame_18
#define EnqueueClaimRecord main_0201bcfc_usa_m2c_sweep_sp2p4_frame_18
#define EnqueueChannelRecordType7 main_0201bd40_usa_m2c_sweep_sp2p4_frame_18
#define EnqueueChannelRecord target_0201b9c4
#define ClearChannelRecord target_0201b554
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
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern s32 EnqueueChannelRecord();
void ClearChannelRecord();

void ClearChannelRecordsForBoth(s32 *arg0, s8 arg1) {
    struct {
        u8 sp0;
        u8 pad_1[3];
        u8 sp4;
        u8 pad_5[11];
        s8 sp10;
        u8 pad_11[7];
    } frame;



    u8 var_r5;

    ClearChannelRecord(arg0, (s32) &frame.sp0);
    frame.sp10 = arg1;
    frame.sp0 = 1;
    var_r5 = 0;
    do {
        frame.sp4 = var_r5;
        EnqueueChannelRecord((s32) arg0, &frame.sp0);
        var_r5 += 1;
    } while ((u32) var_r5 < 2U);
}

void EnqueueChannelRecordsForMask(s32 *arg0, s32 arg1) {
    struct {
        u8 sp0;
        u8 pad_1[15];
        u8 sp10;
        u8 pad_11[7];
    } frame;


    u8 var_r6;

    ClearChannelRecord(arg0, (s32) &frame.sp0);
    frame.sp0 = 2;
    var_r6 = 0;
    do {
        if (arg1 & (1 << var_r6)) {
            frame.sp10 = var_r6;
            EnqueueChannelRecord((s32) arg0, &frame.sp0);
        }
        var_r6 += 1;
    } while ((u32) var_r6 < 0x10U);
}

void EnqueueClaimRecord(s32 *arg0, void *arg1) {
    struct {
        u8 sp0;
        u8 pad_1[3];
        s32 sp4;
        u8 pad_8[8];
        u8 sp10;
        u8 pad_11[7];
    } frame;




    ClearChannelRecord(arg0, (s32) &frame.sp0);
    frame.sp0 = 6;
    frame.sp10 = M2C_FIELD(arg1, u8 *, 4);
    frame.sp4 = M2C_FIELD(arg1, s32 *, 0);
    EnqueueChannelRecord((s32) arg0, &frame.sp0);
}

void EnqueueChannelRecordType7(s32 *arg0, u8 arg1, s32 arg2) {
    struct {
        u8 sp0;
        u8 pad_1[3];
        s32 sp4;
        u8 pad_8[8];
        u8 sp10;
        u8 pad_11[7];
    } frame;




    ClearChannelRecord(arg0, (s32) &frame.sp0);
    frame.sp0 = 7;
    frame.sp10 = arg1;
    frame.sp4 = arg2;
    EnqueueChannelRecord((s32) arg0, &frame.sp0);
}

