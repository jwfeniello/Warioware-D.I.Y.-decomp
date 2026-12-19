/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gpiPeerAcceptedCallback main_02066b30_usa_m2c_consensus_abi_sweep_sp2p4_natural
#define gpiGetPeerByAddr target_02066524
/* NAMES END */

typedef int s32;
typedef short s16;
#define NULL 0

s32 * gpiGetPeerByAddr(void **, s32, s16);

void gpiPeerAcceptedCallback(s32 arg0, s16 arg1, s32 arg2, void **arg3, void **arg4) {
    s32 *temp_r0;

    temp_r0 = gpiGetPeerByAddr(arg4, arg0, arg1);
    if ((temp_r0 != NULL) && (arg3 != NULL)) {
        *temp_r0 = 0x6A;
    }
}

