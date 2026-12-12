/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneTileGauge ov024_021ec474_usa_m2c_consensus_tables_sweep_sp2p4_array5
#define UpdateSceneTileGaugeReversed ov024_021ec710_usa_m2c_consensus_tables_sweep_sp2p4_array5
#define LoadTileResourceAt target_02008fac
#define LoadSceneBackgroundCharData target_02008a28
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern M2C_UNK target_020c94f4;
extern M2C_UNK target_021a0ae4;
extern M2C_UNK target_021a0b34;
extern M2C_UNK target_021f0500;
extern M2C_UNK target_021f0560;
void LoadSceneBackgroundCharData(s32, u32 *, s32, s32);
void LoadTileResourceAt(void *, s32, void *);

void UpdateSceneTileGauge(void *arg0, s32 arg1) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r4;

    temp_r4 = arg1 >> 0xC;
    if (temp_r4 < 8) {
        LoadSceneBackgroundCharData(0x15, *(u32 *)((u8 *)&target_021f0500 + ((temp_r4 * 4))), 0, 1);
        temp_r0 = M2C_FIELD(arg0, s32 *, 0x4475C);
        if ((temp_r0 == 0) || (temp_r4 >= 2)) {
            LoadTileResourceAt(&target_021a0ae4, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42A5C)));
        } else {
            switch (temp_r0) {
            case 0:
                LoadTileResourceAt(&target_021a0ae4, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42A5C)));
                break;
            case 1:
                LoadTileResourceAt(&target_021a0ae4, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42BB0)));
                break;
            default:
                LoadTileResourceAt(&target_021a0ae4, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42C78)));
                break;
            }
        }
    } else {
        M2C_FIELD(&target_020c94f4, s32 *, 0x10) = (s32) (M2C_FIELD(&target_020c94f4, s32 *, 0x10) & ~2);
    }
    if (temp_r4 < 9) {
        LoadSceneBackgroundCharData(0x25, *(u32 *)((u8 *)&target_021f0560 + ((temp_r4 * 4))), 0, 1);
        temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x4475C);
        if ((temp_r0_2 == 0) || (temp_r4 >= 8)) {
            LoadTileResourceAt(&target_021a0b34, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42AFC)));
        } else {
            switch (temp_r0_2) {
            case 0:
                LoadTileResourceAt(&target_021a0b34, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42AFC)));
                break;
            case 1:
                LoadTileResourceAt(&target_021a0b34, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42BD8)));
                break;
            default:
                LoadTileResourceAt(&target_021a0b34, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42CA0)));
                break;
            }
        }
    } else {
        M2C_FIELD(&target_020c94f4, s32 *, 0x138) = (s32) (M2C_FIELD(&target_020c94f4, s32 *, 0x138) & ~2);
    }
    M2C_FIELD(&target_020c94f4, s32 *, 0x10) = (s32) (M2C_FIELD(&target_020c94f4, s32 *, 0x10) & ~4);
    M2C_FIELD(&target_020c94f4, s32 *, 0x138) = (s32) (M2C_FIELD(&target_020c94f4, s32 *, 0x138) & ~4);
}

void UpdateSceneTileGaugeReversed(void *arg0, s32 arg1) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r4;

    temp_r4 = 0xA - (arg1 >> 0xC);
    if (temp_r4 < 8) {
        LoadSceneBackgroundCharData(0x15, *(u32 *)((u8 *)&target_021f0500 + ((temp_r4 * 4))), 0, 1);
        temp_r0 = M2C_FIELD(arg0, s32 *, 0x4475C);
        if ((temp_r0 == 0) || (temp_r4 >= 2)) {
            LoadTileResourceAt(&target_021a0ae4, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42A5C)));
        } else {
            switch (temp_r0) {
            case 0:
                LoadTileResourceAt(&target_021a0ae4, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42A5C)));
                break;
            case 1:
                LoadTileResourceAt(&target_021a0ae4, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42BB0)));
                break;
            default:
                LoadTileResourceAt(&target_021a0ae4, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42C78)));
                break;
            }
        }
        M2C_FIELD(&target_020c94f4, s32 *, 0x10) = (s32) (M2C_FIELD(&target_020c94f4, s32 *, 0x10) | 2);
    } else {
        M2C_FIELD(&target_020c94f4, s32 *, 0x10) = (s32) (M2C_FIELD(&target_020c94f4, s32 *, 0x10) & ~2);
    }
    if (temp_r4 < 9) {
        LoadSceneBackgroundCharData(0x25, *(u32 *)((u8 *)&target_021f0560 + ((temp_r4 * 4))), 0, 1);
        temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x4475C);
        if ((temp_r0_2 == 0) || (temp_r4 >= 8)) {
            LoadTileResourceAt(&target_021a0b34, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42AFC)));
        } else {
            switch (temp_r0_2) {
            case 0:
                LoadTileResourceAt(&target_021a0b34, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42AFC)));
                break;
            case 1:
                LoadTileResourceAt(&target_021a0b34, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42BD8)));
                break;
            default:
                LoadTileResourceAt(&target_021a0b34, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42CA0)));
                break;
            }
        }
        M2C_FIELD(&target_020c94f4, s32 *, 0x138) = (s32) (M2C_FIELD(&target_020c94f4, s32 *, 0x138) | 2);
        return;
    }
    M2C_FIELD(&target_020c94f4, s32 *, 0x138) = (s32) (M2C_FIELD(&target_020c94f4, s32 *, 0x138) & ~2);
}

