/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AbortConnectionAndClearFlags main_02023f94_usa_recovered_types
#define AbortConnectionStage target_02023524
#define PollStateFlags target_0202359c
#define CancelPendingConnectionOp target_02023970
#define MarkConnectionStateDone target_02023a14
#define ClearTransferFlagsBoth target_02025094
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 AbortConnectionStage();
 PollStateFlags();
 CancelPendingConnectionOp();
 MarkConnectionStateDone();
s32 ClearTransferFlagsBoth();
s32 target_022162bc();

void AbortConnectionAndClearFlags(u8 *arg0) {
    s32 temp_r0;
    s32 var_r0;

    temp_r0 = PollStateFlags(arg0, 1, 1);
    switch (temp_r0) {
    case 2:
        return;
    default: case 3:
    case 1:
        if (ClearTransferFlagsBoth(arg0) == 0) {
            return;
        }
        if (M2C_FIELD(arg0, u8 *, 0xF66) != 0) {
            if (target_022162bc() == 1) {
                var_r0 = 1;
            } else {
                var_r0 = 0;
            }
            if (var_r0 != 0) {
                M2C_FIELD(arg0, u8 *, 0xF66) = 0U;
                if (M2C_FIELD(arg0, u8 *, 0xF6C) != 0) {
                    if (M2C_FIELD(arg0, s32 *, 0xF84) != 0) {
                        CancelPendingConnectionOp(arg0);
                    }
                    M2C_FIELD(arg0, u8 *, 0xF6C) = 0U;
                    return;
                }
            }
            return;
        }
        AbortConnectionStage(arg0, 0);
        M2C_FIELD(arg0, s8 *, 0xF64) = 0;
        M2C_FIELD(arg0, u8 *, 0xF6C) = 0U;
        M2C_FIELD(arg0, s8 *, 0xF6D) = 0;
        MarkConnectionStateDone(arg0);
        return;
    }
}
