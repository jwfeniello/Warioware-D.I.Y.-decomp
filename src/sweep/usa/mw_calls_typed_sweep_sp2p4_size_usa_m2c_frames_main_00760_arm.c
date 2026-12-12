/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define QueueChannelEventRecord main_0201bd80_usa_m2c_sweep_sp2p4_frame_18_s
#define EnqueueChannelPacketRecord main_0201bde8_usa_m2c_sweep_sp2p4_frame_16_s
#define QueueChannelCommandRecord main_0201be58_usa_m2c_sweep_sp2p4_frame_18_s
#define ContainsMessage target_0201b97c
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
extern s32 ContainsMessage();
extern s32 EnqueueChannelRecord();
void ClearChannelRecord();

void QueueChannelEventRecord(s32 *arg0, void *arg1) {
    struct {
        u8 sp0;
        u8 pad_1[3];
        s32 sp4;
        s8 sp8;
        u8 pad_9[3];
        s32 spC;
        s8 sp10;
        u8 pad_11[7];
    } frame;






    ClearChannelRecord(arg0, (s32) &frame.sp0);
    frame.sp0 = 8;
    frame.sp10 = (s8) M2C_FIELD(arg1, s32 *, 0x2C);
    frame.sp4 = M2C_FIELD(arg1, s32 *, 0x30);
    frame.sp8 = (s8) M2C_FIELD(arg1, s32 *, 0x28);
    frame.spC = M2C_FIELD(arg1, s32 *, 0x14);
    if (ContainsMessage(arg0, &frame.sp0) == 0) {
        EnqueueChannelRecord((s32) arg0, &frame.sp0);
    }
}

void EnqueueChannelPacketRecord(s32 *arg0, void *arg1) {
    struct {
        u8 sp0;
        u8 pad_1[3];
        s32 sp4;
        s32 sp8;
        s8 spC;
        u8 pad_d[3];
        s8 sp10;
        u8 pad_11[3];
        s16 sp14;
    } frame;







    ClearChannelRecord(arg0, (s32) &frame.sp0);
    frame.sp0 = 9;
    frame.sp10 = (s8) M2C_FIELD(arg1, s32 *, 0x2C);
    frame.sp4 = M2C_FIELD(arg1, s32 *, 0x30);
    frame.sp8 = M2C_FIELD(arg1, s32 *, 0x18);
    frame.spC = (s8) M2C_FIELD(arg1, s32 *, 0x28);
    if (ContainsMessage(arg0, &frame.sp0) == 0) {
        frame.sp14 = 0x1E;
        EnqueueChannelRecord((s32) arg0, &frame.sp0);
    }
}

void QueueChannelCommandRecord(s32 *arg0, u8 arg1, s32 arg2, s32 arg3, s32 arg4) {
    struct {
        u8 sp0;
        u8 pad_1[3];
        s32 sp4;
        s32 sp8;
        s8 spC;
        u8 pad_d[3];
        u8 sp10;
        u8 pad_11[7];
    } frame;






    ClearChannelRecord(arg0, (s32) &frame.sp0);
    frame.sp0 = 0xA;
    frame.sp10 = arg1;
    frame.sp4 = arg2;
    frame.sp8 = arg3;
    frame.spC = (s8) arg4;
    if (ContainsMessage(arg0, &frame.sp0) == 0) {
        EnqueueChannelRecord((s32) arg0, &frame.sp0);
    }
}

