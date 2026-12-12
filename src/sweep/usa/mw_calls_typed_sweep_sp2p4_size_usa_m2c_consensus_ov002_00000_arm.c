/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectEntryIfAvailable ov002_021e2348_usa_m2c_consensus_sweep_sp2p4_byte_s
#define PlayEntrySoundEffect_021e66b0 target_021e66b0
#define UpdateSelectedEntryActions target_021e9494
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern s32 target_021a2cc4;
void PlayEntrySoundEffect_021e66b0(void *, void *, s32);
void UpdateSelectedEntryActions(void *, s32);

void SelectEntryIfAvailable(void *arg0, void *arg1) {
    u8 temp_r1;

    temp_r1 = M2C_FIELD(arg1, u8 *, 0xBC);
    if ((target_021a2cc4 != temp_r1) && (M2C_FIELD((((void *)arg0) + temp_r1), u8 *, 0x2DC54) != 0)) {
        UpdateSelectedEntryActions(arg0, (s32) temp_r1);
        PlayEntrySoundEffect_021e66b0(arg0, arg1, 0);
    }
}

