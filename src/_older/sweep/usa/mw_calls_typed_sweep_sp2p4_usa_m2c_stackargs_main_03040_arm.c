/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SOCLi_SocketGetNextPtr target_0207a558
/* NAMES END */

typedef int s32;
#define NULL 0

extern void *target_021cd9b4;
void ** SOCLi_SocketGetNextPtr(void **, s32);

s32 main_0207a5d0_usa_m2c_stackargs_sweep_sp2p4_natural(s32 arg0) {
    if (SOCLi_SocketGetNextPtr(&target_021cd9b4, arg0) != NULL) {
        return 1;
    }
    return 0;
}

