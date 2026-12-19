/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OrbulonStage_UpdateCommand ov024_021ec474_usa_m2c_tables_sweep_sp2p4_array5
#define OrbulonStage_UpdateResult ov024_021ec710_usa_m2c_tables_sweep_sp2p4_array5
#define LoadTileResourceAt target_02008fac
#define gScreens target_020c94f4
#define gMainBg1 target_021a0ae4
#define gSubBg1 target_021a0b34
#define LoadSceneBackgroundCharData target_02008a28
#define gOrbulonMainOpenCharacters target_021f0500
#define gOrbulonSubOpenCharacters target_021f0560
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

M2C_UNK LoadSceneBackgroundCharData();
M2C_UNK LoadTileResourceAt();
extern M2C_UNK gScreens;
extern M2C_UNK gMainBg1;
extern M2C_UNK gSubBg1;
extern M2C_UNK gOrbulonMainOpenCharacters;
extern M2C_UNK gOrbulonSubOpenCharacters;

void OrbulonStage_UpdateCommand(void *arg0, s32 arg1) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r4;

    temp_r4 = arg1 >> 0xC;
    if (temp_r4 < 8) {
        LoadSceneBackgroundCharData(0x15, *(u32 *)((u8 *)&gOrbulonMainOpenCharacters + ((temp_r4 * 4))), 0, 1);
        temp_r0 = M2C_FIELD(arg0, s32 *, 0x4475C);
        if ((temp_r0 == 0) || (temp_r4 >= 2)) {
            LoadTileResourceAt(&gMainBg1, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42A5C)));
        } else {
            switch (temp_r0) {
            case 0:
                LoadTileResourceAt(&gMainBg1, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42A5C)));
                break;
            case 1:
                LoadTileResourceAt(&gMainBg1, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42BB0)));
                break;
            default:
                LoadTileResourceAt(&gMainBg1, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42C78)));
                break;
            }
        }
    } else {
        M2C_FIELD(&gScreens, s32 *, 0x10) = (s32) (M2C_FIELD(&gScreens, s32 *, 0x10) & ~2);
    }
    if (temp_r4 < 9) {
        LoadSceneBackgroundCharData(0x25, *(u32 *)((u8 *)&gOrbulonSubOpenCharacters + ((temp_r4 * 4))), 0, 1);
        temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x4475C);
        if ((temp_r0_2 == 0) || (temp_r4 >= 8)) {
            LoadTileResourceAt(&gSubBg1, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42AFC)));
        } else {
            switch (temp_r0_2) {
            case 0:
                LoadTileResourceAt(&gSubBg1, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42AFC)));
                break;
            case 1:
                LoadTileResourceAt(&gSubBg1, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42BD8)));
                break;
            default:
                LoadTileResourceAt(&gSubBg1, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42CA0)));
                break;
            }
        }
    } else {
        M2C_FIELD(&gScreens, s32 *, 0x138) = (s32) (M2C_FIELD(&gScreens, s32 *, 0x138) & ~2);
    }
    M2C_FIELD(&gScreens, s32 *, 0x10) = (s32) (M2C_FIELD(&gScreens, s32 *, 0x10) & ~4);
    M2C_FIELD(&gScreens, s32 *, 0x138) = (s32) (M2C_FIELD(&gScreens, s32 *, 0x138) & ~4);
}

void OrbulonStage_UpdateResult(void *arg0, s32 arg1) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r4;

    temp_r4 = 0xA - (arg1 >> 0xC);
    if (temp_r4 < 8) {
        LoadSceneBackgroundCharData(0x15, *(u32 *)((u8 *)&gOrbulonMainOpenCharacters + ((temp_r4 * 4))), 0, 1);
        temp_r0 = M2C_FIELD(arg0, s32 *, 0x4475C);
        if ((temp_r0 == 0) || (temp_r4 >= 2)) {
            LoadTileResourceAt(&gMainBg1, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42A5C)));
        } else {
            switch (temp_r0) {
            case 0:
                LoadTileResourceAt(&gMainBg1, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42A5C)));
                break;
            case 1:
                LoadTileResourceAt(&gMainBg1, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42BB0)));
                break;
            default:
                LoadTileResourceAt(&gMainBg1, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42C78)));
                break;
            }
        }
        M2C_FIELD(&gScreens, s32 *, 0x10) = (s32) (M2C_FIELD(&gScreens, s32 *, 0x10) | 2);
    } else {
        M2C_FIELD(&gScreens, s32 *, 0x10) = (s32) (M2C_FIELD(&gScreens, s32 *, 0x10) & ~2);
    }
    if (temp_r4 < 9) {
        LoadSceneBackgroundCharData(0x25, *(u32 *)((u8 *)&gOrbulonSubOpenCharacters + ((temp_r4 * 4))), 0, 1);
        temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x4475C);
        if ((temp_r0_2 == 0) || (temp_r4 >= 8)) {
            LoadTileResourceAt(&gSubBg1, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42AFC)));
        } else {
            switch (temp_r0_2) {
            case 0:
                LoadTileResourceAt(&gSubBg1, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42AFC)));
                break;
            case 1:
                LoadTileResourceAt(&gSubBg1, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42BD8)));
                break;
            default:
                LoadTileResourceAt(&gSubBg1, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42CA0)));
                break;
            }
        }
        M2C_FIELD(&gScreens, s32 *, 0x138) = (s32) (M2C_FIELD(&gScreens, s32 *, 0x138) | 2);
        return;
    }
    M2C_FIELD(&gScreens, s32 *, 0x138) = (s32) (M2C_FIELD(&gScreens, s32 *, 0x138) & ~2);
}

