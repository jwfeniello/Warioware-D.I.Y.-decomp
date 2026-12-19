/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FreePopularValues main_02074d70_usa_m2c_sweep_sp2p4_natural_s
#define SBReleaseStr target_0207458c
/* NAMES END */

typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 SBReleaseStr();

void FreePopularValues(void *arg0) {
    s32 var_r4;

    var_r4 = 0;
    if ((s32) M2C_FIELD(arg0, s32 *, 0x480) > 0) {
        do {
            SBReleaseStr(arg0, M2C_FIELD((arg0 + (var_r4 * 4)), s8 **, 0x84));
            var_r4 += 1;
        } while (var_r4 < (s32) M2C_FIELD(arg0, s32 *, 0x480));
    }
    M2C_FIELD(arg0, s32 *, 0x480) = 0;
}

