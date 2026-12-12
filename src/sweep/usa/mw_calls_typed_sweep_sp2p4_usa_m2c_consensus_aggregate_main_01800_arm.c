/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BeginPreviewIfReady_0203ef88 main_0203ef88_usa_m2c_consensus_sweep_sp2p4_aggregate
#define UpdatePreviewWorker target_0202c054
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_020bfc00;
extern s32 target_021a2d24;
extern s32 target_021a5d24;
s32 UpdatePreviewWorker(void *, M2C_UNK *);

void BeginPreviewIfReady_0203ef88(void *arg0) {
    if (UpdatePreviewWorker(&target_021a2d24, &target_021a5d24) == 0) {
        return;
    }
    M2C_FIELD(arg0, Copy2 *, 0x8938) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
}

