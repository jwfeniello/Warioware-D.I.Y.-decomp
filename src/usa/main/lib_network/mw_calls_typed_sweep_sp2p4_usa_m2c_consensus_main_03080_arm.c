/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OS_DestroyThread target_0209334c
#define WakeThreadIfNotDone target_020933e0
#define reset_network_vars target_0207af34
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern s32 target_021cdcec;
extern s32 target_021cddac;
extern s8 target_021cdb44;
s32 target_0207b2a8(void);
s32 OS_DestroyThread(M2C_UNK *);
s32 WakeThreadIfNotDone(void *);
void reset_network_vars(s32);

void main_0207b308_usa_m2c_consensus_sweep_sp2p4_natural(void) {
    target_0207b2a8();
    WakeThreadIfNotDone(&target_021cdcec);
    OS_DestroyThread(&target_021cddac);
    M2C_FIELD(&target_021cdb44, s32 *, 0x54) = 0;
    reset_network_vars(0);
    M2C_FIELD(&target_021cdb44, s32 *, 0x58) = 0;
    M2C_FIELD(&target_021cdb44, s32 *, 0x5C) = 0;
}

