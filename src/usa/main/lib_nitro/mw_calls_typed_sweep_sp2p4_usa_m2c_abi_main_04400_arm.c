/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RunExitHandlersThenExit main_020a79c8_usa_m2c_abi_sweep_sp2p4_natural
#define RunExitCallbackList target_020b5ed0
#define ExitProgram target_020a7a14
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

M2C_UNK RunExitCallbackList();
extern M2C_UNK target_021ddc70;
void ExitProgram();

void RunExitHandlersThenExit(M2C_UNK arg0) {
    if (M2C_FIELD(&target_021ddc70, s32 *, 0xC) == 0) {
        RunExitCallbackList();
        if (M2C_FIELD(&target_021ddc70, M2C_UNK (**)(), 4) != NULL) {
            M2C_FIELD(&target_021ddc70, M2C_UNK (**)(), 4)();
            M2C_FIELD(&target_021ddc70, M2C_UNK (**)(), 4) = NULL;
        }
    }
    ExitProgram(arg0);
}

