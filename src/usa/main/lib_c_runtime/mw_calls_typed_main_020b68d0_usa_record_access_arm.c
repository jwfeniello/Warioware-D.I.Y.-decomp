/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MemClear main_020b68d0_usa_record_access
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef signed char s8;
#define NULL 0

void * MemClear(s8 *arg0, s32 arg1) {
    s32 var_r1;
    s8 *var_r3;

    var_r1 = arg1;
    var_r3 = arg0;
    if ((arg0 != NULL) && (var_r1 != 0)) {
        do {
            *var_r3 = 0;
            var_r3 += 1;
            var_r1 -= 1;
        } while (var_r1 != 0);
    }
    return arg0;
}
