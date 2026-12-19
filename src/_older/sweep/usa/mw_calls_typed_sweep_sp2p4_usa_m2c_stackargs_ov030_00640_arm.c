/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_KBlIsInit ov030_0222a964_usa_m2c_stackargs_sweep_sp2p4_natural
#define gDwcUtilKeyboard target_022556bc
/* NAMES END */

typedef int s32;
#define NULL 0

extern void *gDwcUtilKeyboard;

s32 DWCi_KBlIsInit(void) {
    if (gDwcUtilKeyboard != NULL) {
        return 1;
    }
    return 0;
}

