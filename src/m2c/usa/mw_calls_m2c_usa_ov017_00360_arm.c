/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawFrameSizePickerTilemap_021fe378 ov017_021fe378_usa_m2c
#define LoadTwoResources target_0200136c
#define FillTilemapRange target_02008e20
#define LoadScreenTilemap target_02009380
#define DrawNumber target_02037970
#define ClearTopScreenTilemap target_02038c68
#define GetFreeObjectTileCount target_0203135c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 LoadTwoResources();
 FillTilemapRange();
 LoadScreenTilemap();
 DrawNumber();
 ClearTopScreenTilemap();
extern M2C_UNK target_021a0ad0;
extern M2C_UNK target_021a0b0c;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_02206ca4;
extern M2C_UNK target_02206de4;
u32 GetFreeObjectTileCount();

void DrawFrameSizePickerTilemap_021fe378(M2C_UNK arg0) {
    LoadTwoResources(&target_02206ca4);
    LoadScreenTilemap(&target_021a0ad0, &target_02206de4, 0, 0);
    FillTilemapRange(&target_021a0b0c, 0);
    DrawNumber(&target_021a0ad0, 0x17, 6, GetFreeObjectTileCount(M2C_FIELD(&target_021cad24, s32 *, 0xB2C)), 3, 0xF);
    ClearTopScreenTilemap(arg0);
}

