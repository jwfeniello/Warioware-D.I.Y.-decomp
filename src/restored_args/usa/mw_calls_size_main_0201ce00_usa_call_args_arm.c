/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReceiveChannelPacketData main_0201ce00_usa_call_args
#define GetPendingByteCount target_02018be8
#define MemCopyWrapper target_0201856c
#define OperatorDelete_02002878 target_02002878
#define ConstructAudioRecorder target_0201988c
#define DoNothing_0201d68c target_0201d68c
#define DoNothing_0201d6b0 target_0201d6b0
#define DestroyMemberAtE4 target_0201d6b4
#define DrainChannelAndReset target_0201db08
#define SetIrqDisableBit target_02094b80
#define ComputeChannelMask target_0201c684
#define GetReceiveBufferSize target_0201d3ec
#define GetSendBufferSize target_0201d454
#define GetChannelBuffer target_0201eb90
#define FitsChannelPacketSize target_0201f358
#define DisableIrq target_02094b6c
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
 MemCopyWrapper(int);
 ConstructAudioRecorder();
 DoNothing_0201d68c();
 DoNothing_0201d6b0();
 DestroyMemberAtE4();
 DrainChannelAndReset();
 SetIrqDisableBit();
extern M2C_UNK target_020b76cc;
extern M2C_UNK target_020b76d4;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020c090c;
extern s32 **target_021a2b34;
extern s32 GetPendingByteCount();
extern s32 ComputeChannelMask();
extern s32 GetReceiveBufferSize();
extern s32 GetSendBufferSize();
extern s32 GetChannelBuffer();
extern s32 FitsChannelPacketSize();
extern s32 DisableIrq();
extern s32 target_020c09d8;
extern u32 target_020c0918;
extern u32 target_020c0920;

void ReceiveChannelPacketData(void *arg0, void *arg1, s32 arg2) {
    if (arg2 != M2C_FIELD(arg1, s32 *, 0x18)) {
        return;
    }
    if ((M2C_FIELD(arg1, s32 *, 0xC) != 0) && (GetPendingByteCount(arg1) == 0)) {
        if (M2C_FIELD(arg1, s32 *, 0xC) == 0) {
            return;
        }
        if (GetPendingByteCount(arg1) == 0) {
            M2C_FIELD(arg1, s8 *, 0x20) = 1;
        }
        return;
    }
    if (M2C_FIELD(arg1, s32 *, 0xC) == 0) {
        return;
    }
    if (M2C_FIELD(arg1, s32 *, 0x14) != M2C_FIELD(arg1, s32 *, 0x1C)) {
        MemCopyWrapper(0x10e1U);
    }
    M2C_FIELD(arg1, s32 *, 0x18) = (s32) (M2C_FIELD(arg1, s32 *, 0x18) + 1);
    M2C_FIELD(arg1, s32 *, 0x14) = 0;
}
