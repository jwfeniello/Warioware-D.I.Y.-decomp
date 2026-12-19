/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define sakeiFreeOutputRecords main_02077b48_usa_m2c_stackargs_sweep_sp2p4_natural_s
#define gsifree target_0205122c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

void gsifree(void *);

void sakeiFreeOutputRecords(s32 arg0, s32 arg1, s32 *arg2) {
    s32 var_r5;
    s32 var_r6;
    void *temp_r0;
    void *temp_r1;
    void *temp_r1_2;

    if (arg2 == NULL) {
        return;
    }
    var_r5 = 0;
    if (arg1 > 0) {
        do {
            var_r6 = 0;
            if (arg0 > 0) {
                do {
                    temp_r1 = arg2[var_r5] + (var_r6 * 0x10);
                    if (M2C_FIELD(temp_r1, s32 *, 4) == 8) {
                        temp_r0 = M2C_FIELD(temp_r1, void **, 8);
                        if (temp_r0 != NULL) {
                            gsifree(temp_r0);
                        }
                    }
                    temp_r1_2 = arg2[var_r5] + (var_r6 * 0x10);
                    if (M2C_FIELD(temp_r1_2, s32 *, 4) == 5) {
                        gsifree(M2C_FIELD(temp_r1_2, void **, 8));
                    }
                    var_r6 += 1;
                } while (var_r6 < arg0);
            }
            gsifree((void *) arg2[var_r5]);
            var_r5 += 1;
        } while (var_r5 < arg1);
    }
    gsifree(arg2);
}

