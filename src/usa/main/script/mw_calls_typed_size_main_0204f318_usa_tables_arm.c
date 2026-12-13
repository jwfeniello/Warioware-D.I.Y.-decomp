/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadSceneScriptTilemap main_0204f318_usa_tables
#define LoadScreenTilemap target_02009380
#define LoadTwoResources target_0200136c
#define gSubBg1 target_021a0b34
#define gBgLayers target_021a0ad0
#define FillTilemapRange target_02008e20
#define FillTileGrid target_020095d4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern M2C_UNK target_020b86a8;
extern M2C_UNK target_020b86c4;
extern M2C_UNK target_020b86c8;
extern M2C_UNK target_021a0b0c;
extern M2C_UNK gSubBg1;
extern s32 target_020c2ce8;
extern s32 gBgLayers;
extern s32 target_021a0b20;
void LoadTwoResources(M2C_UNK *);
void FillTilemapRange(void *, u16);
void LoadScreenTilemap(void *, M2C_UNK *, s32, s32);
void FillTileGrid(void *, s32);

void LoadSceneScriptTilemap(void *arg0, u32 arg1, u8 arg2, u8 arg3) {
    M2C_UNK *var_r4;
    s32 *var_r1;
    s32 *var_r6;
    s32 temp_r6;

    LoadTwoResources(&target_020c2ce8);
    if (arg1 != 0) {
        var_r4 = &gSubBg1;
        var_r6 = &target_021a0b20;
    } else {
        var_r4 = &target_021a0b0c;
        var_r6 = &gBgLayers;
    }
    if ((arg2 == 0) || ((u32) arg2 > 2U)) {
        FillTilemapRange(var_r4, 0U);
        if (arg1 != 0) {
            var_r1 = M2C_FIELD(&target_020b86a8, s32 **, 8);
        } else {
            var_r1 = M2C_FIELD(&target_020b86a8, s32 **, 0);
        }
        LoadScreenTilemap(var_r6, var_r1, 0, 0);
        return;
    }
    LoadScreenTilemap(var_r6, M2C_FIELD(&target_020b86a8, s32 **, 4), 0, 0);
    LoadTwoResources(&target_020c2ce8);
    temp_r6 = (arg2 - 1) * 0xC;
    LoadScreenTilemap(var_r4, *(u32 *)((u8 *)&target_020b86c4 + (temp_r6)), 0, 0);
    if (*(s16 *)((u8 *)&target_020b86c8 + (temp_r6)) != -1) {
        return;
    }
    FillTileGrid(var_r4, (s32) arg3);
}

