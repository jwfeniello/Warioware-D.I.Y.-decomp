
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern s32 target_02242820();

void ov030_02242854_usa_m2c_sweep_sp2p4_natural_s(s32 arg0, s32 arg1, s32 arg2) {
    s32 var_r2;
    s32 var_r5;
    void *temp_r0;
    void *temp_r1;

    var_r5 = arg1;
    temp_r0 = (void *) target_02242820();
    var_r2 = 0;
    if (arg0 > 0) {
        do {
            temp_r1 = temp_r0 + (var_r2 * 4);
            var_r2 += 1;
            M2C_FIELD(temp_r1, s32 *, 4) = var_r5;
            var_r5 += arg2;
        } while (var_r2 < arg0);
    }
    M2C_FIELD(temp_r0, s8 *, 3) = (s8) arg0;
}

