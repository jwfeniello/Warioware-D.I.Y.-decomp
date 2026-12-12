/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadMenuSlotTilemap ov002_021e74ac_usa_m2c_consensus_tables_sweep_sp2p4_array1
#define LoadTwoResources target_0200136c
#define ReleaseTileBuffer target_02008dec
#define LoadScreenTilemap target_02009380
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;

extern M2C_UNK target_021ed34c;
extern s32 target_021a2c04;
extern s32 target_021f2414;
void LoadTwoResources(M2C_UNK *);
void ReleaseTileBuffer(void *);
void LoadScreenTilemap(void *, M2C_UNK *, s32, s32);

void LoadMenuSlotTilemap(void *arg0, s32 arg1) {
    s32 var_r4;

    var_r4 = arg1;
    LoadTwoResources(&target_021f2414);
    if ((var_r4 == 1) && (target_021a2c04 == 2)) {
        var_r4 = 3;
    }
    if (var_r4 < 0) {
        return;
    }
    if (var_r4 >= 4) {
        return;
    }
    ReleaseTileBuffer(arg0 + 0x2714);
    LoadScreenTilemap(arg0 + 0x2714, *(u32 *)((u8 *)&target_021ed34c + ((var_r4 * 4))), 0, 0);
}

