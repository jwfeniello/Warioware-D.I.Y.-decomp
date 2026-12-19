/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitOsTimerSubsystem main_0209b6b0_usa_recovered_operand
#define PXI_IsCallbackReady target_020971b0
#define TailCall_02097064 target_02097058
#define PXI_SetFifoRecvCallback target_02097164
#define HandleReply target_0209b748
#define WaitByLoop target_0200066d
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern u16 target_021d66cc;
s32 PXI_IsCallbackReady(s32, s32);
void TailCall_02097064(void);
void PXI_SetFifoRecvCallback(s32, void *);
void HandleReply();

s32 InitOsTimerSubsystem(void) {
    s32 temp_r1;

    if (M2C_FIELD(&target_021d66cc, u16 *, 0) != 0) {
        return (s32) &target_021d66cc;
    }
    M2C_FIELD(&target_021d66cc, u16 *, 0) = 1;
    M2C_FIELD(&target_021d66cc, s32 *, 0x1C) = 0;
    M2C_FIELD(&target_021d66cc, s32 *, 0x20) = 0;
    TailCall_02097064();
    if (PXI_IsCallbackReady(8, 1) == 0) {
        do {
            WaitByLoop(0x64);
        } while (PXI_IsCallbackReady(8, 1) == 0);
    }
    PXI_SetFifoRecvCallback(8, HandleReply);
    temp_r1 = *(s32 *)0x027FFC3C;
    M2C_FIELD(&target_021d66cc, s32 *, 8) = temp_r1;
    M2C_FIELD(&target_021d66cc, s32 *, 4) = temp_r1;
    return (s32) &target_021d66cc;
}
