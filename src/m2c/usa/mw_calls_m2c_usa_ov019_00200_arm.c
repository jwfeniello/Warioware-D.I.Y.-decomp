/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestoreEditorBackgroundLayers ov019_021f840c_usa_m2c
#define LoadEditorMenuRowsTilemap ov019_021f84ec_usa_m2c
#define LoadEditorRegionModeTilemap ov019_021f8464_usa_m2c
#define LoadTwoResources target_0200136c
#define FillTilemapRange target_02008e20
#define LoadScreenTilemap target_02009380
#define FillTilemapSequence target_02009770
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 LoadTwoResources();
 FillTilemapRange();
 LoadScreenTilemap();
 FillTilemapSequence();
/* data_020c94f4: background layer settings (words 0x64/0x70 are set for the
 * main screen). data_021a0ad0/021a0b0c: the main-screen tilemaps. */
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_021a0ad0;
extern M2C_UNK target_021a0b0c;
extern M2C_UNK target_0220f170;
extern M2C_UNK target_0220f494;
extern M2C_UNK target_0220f4a4;
extern M2C_UNK target_0220f4b4;

/* Loads the main-screen tilemap 0220f494 and clears the second layer. */
void RestoreEditorBackgroundLayers(void) {
    LoadTwoResources(&target_0220f170);
    LoadScreenTilemap(&target_021a0ad0, &target_0220f494, 0, 0);
    FillTilemapRange(&target_021a0b0c, 0);
    M2C_FIELD(&target_020c94f4, s32 *, 0x64) = 3;
    M2C_FIELD(&target_020c94f4, s32 *, 0x70) = 2;
}

/* Loads the main-screen tilemap 0220f4b4 and fills a 28 x 20 tile sequence. */
void LoadEditorMenuRowsTilemap(void) {
    LoadTwoResources(&target_0220f170);
    LoadScreenTilemap(&target_021a0ad0, &target_0220f4b4, 0, 0);
    FillTilemapRange(&target_021a0b0c, 0);
    FillTilemapSequence(&target_021a0b0c, 2, 4, 0xA001, 0x1C, 0x14);
    M2C_FIELD(&target_020c94f4, s32 *, 0x64) = 2;
    M2C_FIELD(&target_020c94f4, s32 *, 0x70) = 1;
}

/* Loads the main-screen tilemap 0220f4a4 and fills a 28 x 20 tile sequence
 * (palette 11). */
void LoadEditorRegionModeTilemap(void) {
    LoadTwoResources(&target_0220f170);
    LoadScreenTilemap(&target_021a0ad0, &target_0220f4a4, 0, 0);
    FillTilemapRange(&target_021a0b0c, 0);
    FillTilemapSequence(&target_021a0b0c, 2, 4, 0xB001, 0x1C, 0x14);
    M2C_FIELD(&target_020c94f4, s32 *, 0x64) = 3;
    M2C_FIELD(&target_020c94f4, s32 *, 0x70) = 2;
}

