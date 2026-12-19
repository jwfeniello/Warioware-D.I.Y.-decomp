/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SOCL_SocketIsInTrash main_0207a5d0_usa_m2c_stackargs_sweep_sp2p4_natural
#define gSoclSocketTrash target_021cd9b4
#define SOCLi_SocketGetNextPtr target_0207a558
/* NAMES END */

typedef int s32;
#define NULL 0

extern void *gSoclSocketTrash;
void ** SOCLi_SocketGetNextPtr(void **, s32);

s32 SOCL_SocketIsInTrash(s32 arg0) {
    if (SOCLi_SocketGetNextPtr(&gSoclSocketTrash, arg0) != NULL) {
        return 1;
    }
    return 0;
}

