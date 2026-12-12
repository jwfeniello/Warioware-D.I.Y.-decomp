/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructMicrogameRuntime_01ff9bc0 itcm_01ff9bc0_usa_m2c_sweep_sp2p4_byte_s
#define ConstructMicrogameRandom target_01ff8000
#define ConstructFadeState target_020346c0
#define ConstructArrayElements target_020b5f70
#define ResetMicrogameObject target_01ff90cc
#define DoNothing_01ff90e0 target_01ff90e0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 ConstructMicrogameRandom();
 ConstructFadeState();
 ConstructArrayElements();
extern M2C_UNK ResetMicrogameObject;
extern M2C_UNK DoNothing_01ff90e0;

void * ConstructMicrogameRuntime_01ff9bc0(void *arg0) {
    s32 var_r2;
    void *temp_r0;

    ConstructFadeState(((void *)arg0) + 8);
    ConstructArrayElements(((void *)arg0) + 0x50, 0xF, 0x2A14, &ResetMicrogameObject, &DoNothing_01ff90e0);
    ConstructMicrogameRandom(((void *)arg0) + 0x2779C, 0);
    var_r2 = 0;
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s8 *, 0x24) = 0;
    M2C_FIELD(arg0, s8 *, 0x25) = 0;
    M2C_FIELD(arg0, s8 *, 0x26) = 0;
    M2C_FIELD(arg0, s8 *, 0x27) = 0;
    M2C_FIELD(arg0, s8 *, 0x28) = 0;
    M2C_FIELD(arg0, s8 *, 0x29) = 0;
    M2C_FIELD(arg0, s32 *, 0x2C) = 0;
    M2C_FIELD(arg0, s32 *, 0x30) = 0;
    M2C_FIELD(arg0, s32 *, 0x34) = 0;
    M2C_FIELD(arg0, s32 *, 0x38) = 0;
    M2C_FIELD(arg0, s32 *, 0x3C) = 0x78;
    M2C_FIELD(arg0, s8 *, 0x40) = 0;
    M2C_FIELD(arg0, s8 *, 0x41) = 0;
    M2C_FIELD(arg0, s8 *, 0x42) = 0;
    M2C_FIELD(arg0, s8 *, 0x43) = 0;
    M2C_FIELD(arg0, s8 *, 0x44) = 0;
    M2C_FIELD(arg0, s8 *, 0x45) = 0;
    M2C_FIELD(arg0, s32 *, 0x48) = -1;
    M2C_FIELD(arg0, s32 *, 0x4C) = -1;
    M2C_FIELD(arg0, s32 *, 0x277C0) = 0;
    do {
        temp_r0 = arg0 + (var_r2 * 4);
        M2C_FIELD(temp_r0, s32 *, 0x277C4) = 0;
        var_r2 += 1;
        M2C_FIELD(temp_r0, s32 *, 0x277E4) = 0;
    } while (var_r2 < 8);
    return arg0;
}

