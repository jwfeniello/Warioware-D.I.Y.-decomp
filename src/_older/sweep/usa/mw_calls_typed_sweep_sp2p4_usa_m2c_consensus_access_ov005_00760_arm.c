/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetLoadedTitle ov005_02202524_usa_m2c_consensus_access_sweep_sp2p4_calls
#define gSaveWorkBuffer target_021a5d24
#define gSaveWorkBufferTitle target_021a5d40
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

extern s32 gSaveWorkBuffer;
extern s32 gSaveWorkBufferTitle;

s32 * GetLoadedTitle(void *arg0, s32 arg1) {
    s32 *var_r0;

    var_r0 = NULL;
    switch (arg1) {
    case 2:
        M2C_FIELD(&gSaveWorkBuffer, s8 *, 0x34) = 0;
        var_r0 = &gSaveWorkBufferTitle;
        
    default:
        return var_r0;
    case 0:
        M2C_FIELD(&gSaveWorkBuffer, s8 *, 0x34) = 0;
        return &gSaveWorkBufferTitle;
    case 1:
        M2C_FIELD(&gSaveWorkBuffer, s8 *, 0x34) = 0;
        return &gSaveWorkBufferTitle;
    }
}

