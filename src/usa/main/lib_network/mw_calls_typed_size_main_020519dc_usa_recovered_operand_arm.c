/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gsiCoreExecuteTask main_020519dc_usa_recovered_operand
#define current_time target_02050664_a2485757849
/* NAMES END */

typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

M2C_UNK * target_02051608(void);
s32 current_time(s32, s32);
void  target_0205052c_a1(s32);
void  target_02050538_a2(s32, s32);

void gsiCoreExecuteTask(void *arg0, s32 arg1) {
    M2C_UNK (*temp_r1)(s32);
    s32 *temp_r0;
    s32 *temp_r1_2;
    s32 var_r1;
    s32 var_r6;

    temp_r0 = target_02051608();
    var_r6 = -1; M2C_FIELD(arg0, s32 *, 0x1C) = 1;
    M2C_FIELD(arg0, s32 *, 0x10) = 1;
    M2C_FIELD(arg0, s32 *, 0x14) = 1;
    M2C_FIELD(arg0, s32 *, 4) = arg1;
    
    M2C_FIELD(arg0, s32 *, 8) = current_time((s32) temp_r0, 1);
    temp_r1 = M2C_FIELD(arg0, M2C_UNK (**)(s32), 0x24);
    if (temp_r1 != NULL) {
        temp_r1(M2C_FIELD(arg0, s32 *, 0x20));
    }
    target_0205052c_a1((s32) (((void *)temp_r0) + 0x10));
    var_r1 = 0;
loop_3:
    if (M2C_FIELD(&temp_r0[var_r1], s32 *, 0x28) == 0) {
        var_r6 = var_r1;
    } else {
        var_r1 += 1;
        if (var_r1 < 0x28) {
            goto loop_3;
        }
    }
    temp_r1_2 = &temp_r0[var_r6];
    M2C_FIELD(temp_r1_2, void **, 0x28) = arg0;
    target_02050538_a2((s32) (((void *)temp_r0) + 0x10), (s32) temp_r1_2);
}
