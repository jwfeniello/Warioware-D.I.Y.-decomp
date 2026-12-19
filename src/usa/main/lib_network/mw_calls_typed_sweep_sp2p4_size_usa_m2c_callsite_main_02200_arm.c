/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gsCoreShutdown main_0205193c_usa_m2c_callsite_sweep_sp2p4_byte_s
#define gsiCoreCancelTask target_02051a64
/* NAMES END */

typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

M2C_UNK * target_02051608(void);
s32 target_020504fc(s32 *);
void  target_0205052c_a1(s32);
void  target_02050538_a1(s32);
void gsiCoreCancelTask(void *);

void gsCoreShutdown(void) {
    s32 *temp_r0;
    s32 var_r5;
    void *temp_r0_2;

    temp_r0 = target_02051608();
    if (M2C_FIELD(temp_r0, s32 *, 8) == 0) {
        return;
    }
    target_0205052c_a1((s32) (((void *)temp_r0) + 0x10));
    if (target_020504fc(temp_r0) != 0) {
        target_02050538_a1((s32) (((void *)temp_r0) + 0x10));
        return;
    }
    M2C_FIELD(temp_r0, s32 *, 0xC) = 1;
    var_r5 = 0;
    do {
        temp_r0_2 = M2C_FIELD(&temp_r0[var_r5], void **, 0x28);
        if (temp_r0_2 != NULL) {
            gsiCoreCancelTask(temp_r0_2);
        }
        var_r5 += 1;
    } while (var_r5 < 0x28);
    target_02050538_a1((s32) (((void *)temp_r0) + 0x10));
}

