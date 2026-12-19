/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_KB10lIsInit ov030_0222c5fc_usa_m2c_stackargs_sweep_sp2p4_natural
#define gDwcUtilNumberPad target_022556c0
/* NAMES END */

typedef int s32;
#define NULL 0

extern void *gDwcUtilNumberPad;

s32 DWCi_KB10lIsInit(void) {
    if (gDwcUtilNumberPad != NULL) {
        return 1;
    }
    return 0;
}

