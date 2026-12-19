/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NNThink main_0207084c_usa_m2c_stackargs_sweep_sp2p4_natural
#define ArrayLength target_0204f800
#define NegotiateThink target_0207057c
#define ArrayNth target_0204f808
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
#define NULL 0

extern s32 *target_021cd454;
s32 ArrayLength(s32 *);
s32 ArrayNth(s32 *, s32);
void NegotiateThink(void *);

void NNThink(void) {
    s32 var_r5;

    if ((target_021cd454 == NULL) || (ArrayLength(target_021cd454) == 0)) {
        NegotiateThink(NULL);
        return;
    }
    var_r5 = ArrayLength(target_021cd454) - 1;
    if (var_r5 < 0) {
        return;
    }
    do {
        NegotiateThink((void *) ArrayNth(target_021cd454, var_r5));
        var_r5 -= 1;
    } while (var_r5 >= 0);
}

