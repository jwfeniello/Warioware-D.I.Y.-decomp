/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTextEditorModeSprites main_0203c72c_usa_boundedarrays
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

M2C_UNK SetSpriteAnimationIndex();
M2C_UNK SetControlVisibility();

void UpdateTextEditorModeSprites(void *arg0) {
    struct ObjectArray_arg0_6450_170_3 { u8 before[25680]; u8 items[3][368]; };
    s32 temp_r3;
    s32 var_r1;
    s32 var_r4;
    s32 var_r4_2;

    var_r4 = 0;
    do {
        if (M2C_FIELD(arg0, s32 *, 0xB4D0) == 0) {
            var_r1 = 1;
        } else {
            var_r1 = 0;
        }
        SetControlVisibility((var_r4 * 0x170) + (arg0 + 0x6450), var_r1);
        var_r4 += 1;
    } while (var_r4 < 3);
    var_r4_2 = 0;
    do {
        SetSpriteAnimationIndex((s32)(((struct ObjectArray_arg0_6450_170_3 *)arg0)->items[var_r4_2]) + 0xC8, (s16) ((var_r4_2 * 2) + 0xA));
        var_r4_2 += 1;
    } while (var_r4_2 < 3);
    temp_r3 = M2C_FIELD(arg0, s32 *, 0xB4D4);
    SetSpriteAnimationIndex((temp_r3 * 0x170) + (s32) (arg0 + 0x6450) + 0xC8, (s16) ((temp_r3 * 2) + 0xB));
}

