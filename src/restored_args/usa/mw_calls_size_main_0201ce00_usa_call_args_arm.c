/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReceiveChannelPacketData main_0201ce00_usa_call_args
#define GetPendingByteCount target_02018be8
#define MemCopyWrapper target_0201856c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 MemCopyWrapper(int);
extern s32 GetPendingByteCount();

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
