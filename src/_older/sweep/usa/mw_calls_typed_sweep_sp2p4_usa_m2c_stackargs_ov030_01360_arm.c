/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_WINlIsInit ov030_0223e818_usa_m2c_stackargs_sweep_sp2p4_natural
#define gDwcUtilWindow target_022557bc
/* NAMES END */

typedef int s32;
#define NULL 0

extern void *gDwcUtilWindow;

s32 DWCi_WINlIsInit(void) {
    if (gDwcUtilWindow != NULL) {
        return 1;
    }
    return 0;
}

