/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsSceneVariantSoundEnabled ov020_021e428c_usa_tables
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern M2C_UNK target_021cad24;
extern M2C_UNK target_021e763c;
extern u32 target_021a2c38;

s32 IsSceneVariantSoundEnabled(void) {
    if (target_021a2c38 != 8) {
        return 1;
    }
    if (((u8 *)&target_021e763c)[M2C_FIELD(&target_021cad24, s32 *, 0xB54)] != 0) {
        return 1;
    }
    return 0;
}

