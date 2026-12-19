/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SND_CountFreeCommand main_02096898_usa_m2c_stackargs_sweep_sp2p4_natural
#define gSndCommandWork target_021d4a20
#define OS_DisableInterrupts target_02094b6c
#define OS_RestoreInterrupts target_02094b80
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef s32 M2C_UNK;
#define NULL 0

extern M2C_UNK *gSndCommandWork;
s32 OS_DisableInterrupts(void);
s32 OS_RestoreInterrupts(s32);

s32 SND_CountFreeCommand(void) {
    M2C_UNK *var_r1;
    s32 temp_r0;
    s32 var_r4;

    temp_r0 = OS_DisableInterrupts();
    var_r4 = 0;
    var_r1 = gSndCommandWork;
    if (var_r1 != NULL) {
        do {
            var_r1 = *var_r1;
            var_r4 += 1;
        } while (var_r1 != NULL);
    }
    OS_RestoreInterrupts(temp_r0);
    return var_r4;
}

