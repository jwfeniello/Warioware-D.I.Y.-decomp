/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfigureTransferCallbacksAndReset ov005_021e7a48_usa_m2c_objects_sweep_sp2p4_both
#define gNoCallback target_020bfc00
#define ConfigureSceneCallbacks_021e67f0 target_021e67f0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK gNoCallback;
extern M2C_UNK target_02205eb0;
extern s32 ConfigureSceneCallbacks_021e67f0();

void ConfigureTransferCallbacksAndReset(void *arg0) {
    ConfigureSceneCallbacks_021e67f0(arg0, M2C_FIELD(&target_02205eb0, const Copy2 *, 0x0));
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
}

