/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetMenuPanelLayout main_0204263c_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gNoCallback target_020bfc00
#define UpdateAnimationTimer target_0200d814
#define ApplyLayerScrollAndClip target_02040d04
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK gNoCallback;
void UpdateAnimationTimer(void *);
void ApplyLayerScrollAndClip(void *, void *);

void ResetMenuPanelLayout(void *arg0) {
    UpdateAnimationTimer(arg0 + 0x24);
    M2C_FIELD(arg0, s16 *, 0x38) = 0x100;
    M2C_FIELD(arg0, s16 *, 0x3A) = 0;
    ApplyLayerScrollAndClip(arg0, arg0);
    M2C_FIELD(arg0, Copy2 *, 0x5c) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
    M2C_FIELD(arg0, Copy2 *, 0xb4) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
}

