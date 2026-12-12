/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateObjectCapacityAnimation ov012_021e94fc_usa_lines
#define SetAnimationActive target_0200ee2c
#define SetEntryAnimation target_02011960
#define gSaveManagerHigh target_021cad24
#define CountArtBlocks target_02031200
#define GetFreeObjectTileCount target_0203135c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

M2C_UNK SetAnimationActive();
M2C_UNK SetEntryAnimation();
extern M2C_UNK target_021b5d24;
extern M2C_UNK gSaveManagerHigh;
extern s32 target_021a2c98;
s32 CountArtBlocks();
s32 GetFreeObjectTileCount();

void UpdateObjectCapacityAnimation(s32 arg0) {
    M2C_UNK var_r1;
    s32 temp_r4;
    s32 var_r2;
    s32 var_r5;
    s32 var_r6;

    temp_r4 = GetFreeObjectTileCount(&target_021b5d24);
    var_r5 = 0;
    var_r6 = 0;
    do {
        if (M2C_FIELD((arg0 + var_r6), u8 *, 0x1E828) != 0) {
            var_r5 += CountArtBlocks(M2C_FIELD(&gSaveManagerHigh, s32 *, 0xB2C), target_021a2c98, var_r6);
        }
        var_r6 += 1;
    } while (var_r6 < 4);
    if (var_r5 > 0) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    SetAnimationActive(arg0 + 0x8CE4, var_r1);
    if (var_r5 == 0) {
        return;
    }
    if (temp_r4 >= var_r5) {
        var_r2 = 0;
    } else {
        var_r2 = 2;
    }
    SetEntryAnimation(arg0 + 0x8CE4, 0, var_r2);
}

