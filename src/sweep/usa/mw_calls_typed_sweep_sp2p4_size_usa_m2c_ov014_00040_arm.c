/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadSelectedTabTilemap ov014_021e1994_usa_m2c_sweep_sp2p4_byte_s
#define gScreens target_020c94f4
#define LoadTileResourceAt target_02008fac
#define DrawSelectedRecordPreview target_021e1e3c
#define gBgLayers target_021a0ad0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 LoadTileResourceAt();
 DrawSelectedRecordPreview();
extern M2C_UNK gScreens;
extern M2C_UNK gBgLayers;
extern s32 target_021a2c10;

void LoadSelectedTabTilemap(void *arg0) {
    LoadTileResourceAt(&gBgLayers, 0, (target_021a2c10 * 0x14) + (((void *)arg0) + 0x25DC));
    switch (target_021a2c10) {
    case 1:
        M2C_FIELD(&gScreens, s32 *, 0x138) = (s32) (M2C_FIELD(&gScreens, s32 *, 0x138) & ~9);
        return;
    case 0:
        DrawSelectedRecordPreview(arg0);
        M2C_FIELD(&gScreens, s32 *, 0x138) = (s32) (M2C_FIELD(&gScreens, s32 *, 0x138) | 9);
        return;
    }
}

