/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimateTilemapRevealStep ov018_021e94b0_usa_m2c_consensus_sweep_sp2p4_aggregate_s
#define CopyTilemapRectangle target_0200906c
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_021a0ad0;
void CopyTilemapRectangle(void *, s32, s32, u32, u32, void *, s32, s32);
void SetControlVisibility(void *, s32);

void AnimateTilemapRevealStep(s32 arg0, void *arg1) {
    u32 temp_r6;

    temp_r6 = ((s32) M2C_FIELD(arg1, s32 *, 0xC) >> 0xC) + 1;
    CopyTilemapRectangle(&target_021a0ad0, 3, 1, temp_r6, 0x13U, arg0 + 0x25C4, 3, 1);
    if (temp_r6 == 0x18) {
        SetControlVisibility(arg0 + 0x1A3BC, 1);
        M2C_FIELD(arg1, Copy2 *, 0x5c) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    }
}

