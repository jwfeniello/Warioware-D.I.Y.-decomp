/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScrollShelfBackground main_0203fd00_usa_m2c_stackargs_sweep_sp2p4_byte
#define GetShelfSlotX main_020402fc_usa_m2c_stackargs_sweep_sp2p4_natural
#define GetTilemapCellAddress target_020099ec
#define MIi_CpuCopyFast target_020955c4
#define GetDisplayObjectX target_0200eed4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))

extern M2C_UNK target_021a0af8;
extern u64 target_020b3f68_pair();
s16 GetDisplayObjectX(void *);
u16 * GetTilemapCellAddress(void *, u32, s32);
void MIi_CpuCopyFast(u32 *, s32, u32);

void ScrollShelfBackground(void *arg0) {
    s32 temp_r1;
    s32 temp_r1_2;
    s32 temp_r6;
    u16 *temp_r4;
    u16 *temp_r5;

    if (M2C_FIELD(arg0, void **, 0xE4) == NULL) {
        return;
    }
    temp_r5 = GetTilemapCellAddress(&target_021a0af8, 0U, 3);
    temp_r4 = GetTilemapCellAddress(&target_021a0af8, 0x20U, 3);
    temp_r1 = 0 - GetDisplayObjectX(((void *)arg0) + 0x8804);
    temp_r1_2 = ((s32) (temp_r1 + ((u32) (temp_r1 >> 2) >> 0x1D)) >> 3) - 4;
    temp_r6 = (s32) (temp_r1_2 + ((u32) (temp_r1_2 >> 4) >> 0x1B)) >> 5;
    if (temp_r6 & 1) {
        MIi_CpuCopyFast((u32 *) GetTilemapCellAddress(M2C_FIELD(arg0, void **, 0xE4), 0U, (temp_r6 + 1) * 0x12), (s32) temp_r5, 0x480U);
        MIi_CpuCopyFast((u32 *) GetTilemapCellAddress(M2C_FIELD(arg0, void **, 0xE4), 0U, temp_r6 * 0x12), (s32) temp_r4, 0x480U);
        return;
    }
    MIi_CpuCopyFast((u32 *) GetTilemapCellAddress(M2C_FIELD(arg0, void **, 0xE4), 0U, temp_r6 * 0x12), (s32) temp_r5, 0x480U);
    MIi_CpuCopyFast((u32 *) GetTilemapCellAddress(M2C_FIELD(arg0, void **, 0xE4), 0U, (temp_r6 + 1) * 0x12), (s32) temp_r4, 0x480U);
}

s16 GetShelfSlotX(void *arg0, u8 arg1, s32 arg2) {
    if (arg2 >= (s32) M2C_FIELD(arg0, s32 *, 0x9998)) {
        return 0x20;
    }
    return (s16) ((arg2 * 0xD8) + 0x30 + (SECOND_REG(target_020b3f68_pair((s32) arg1, 6)) << 5));
}

