/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NNS_FndAllocFromExpHeapEx main_02087ec8_usa_context
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

 target_02087c30();
 target_02087ce4();

void NNS_FndAllocFromExpHeapEx(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_r1;
    s32 var_r1;

    var_r1 = arg1;
    if (var_r1 == 0) {
        var_r1 = 1;
    }
    temp_r1 = (var_r1 + 3) & ~3;
    if (arg2 >= 0) {
        target_02087c30(arg0, temp_r1, arg2);
        return;
    }
    target_02087ce4(arg0, temp_r1, 0 - arg2);
}

