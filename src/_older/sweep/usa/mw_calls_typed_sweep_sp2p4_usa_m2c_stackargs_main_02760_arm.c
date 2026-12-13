/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetField00 target_0204f800
#define GetArrayElement target_0204f808
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
#define NULL 0

extern s32 *target_021cd454;
s32 GetField00(s32 *);
s32 GetArrayElement(s32 *, s32);
void target_0207057c(void *);

void main_0207084c_usa_m2c_stackargs_sweep_sp2p4_natural(void) {
    s32 var_r5;

    if ((target_021cd454 == NULL) || (GetField00(target_021cd454) == 0)) {
        target_0207057c(NULL);
        return;
    }
    var_r5 = GetField00(target_021cd454) - 1;
    if (var_r5 < 0) {
        return;
    }
    do {
        target_0207057c((void *) GetArrayElement(target_021cd454, var_r5));
        var_r5 -= 1;
    } while (var_r5 >= 0);
}

