/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyCurrentEditorCellData ov019_021fd558_usa_m2c_consensus_sweep_dsi12_natural_o2p
#define CountUsedEditorObjectSlots target_0202eca8
#define MemCopyAsm target_020956d8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern void *target_021cb850;
s32 CountUsedEditorObjectSlots(void *, s32, s32, M2C_UNK *);
void MemCopyAsm(void *, u32, u32);

void CopyCurrentEditorCellData(void *arg0) {
    CountUsedEditorObjectSlots(target_021cb850, M2C_FIELD(arg0, s32 *, 0x2B768), M2C_FIELD(arg0, s32 *, 0x2B76C), arg0 + 0x2B770);
    MemCopyAsm(arg0 + 0x2B848, (M2C_FIELD(arg0, s32 *, 0x2B76C) * 6) + (s32) (target_021cb850 + 0xE5B9), 6U);
}

