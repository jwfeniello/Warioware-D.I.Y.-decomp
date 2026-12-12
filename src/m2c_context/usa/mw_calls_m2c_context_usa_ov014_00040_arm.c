/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsRecordTabAvailable ov014_021e25fc_usa_context
#define gEditLock target_021a2c24
#define gSaveManagerHigh target_021cad24
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern M2C_UNK gSaveManagerHigh;
extern s32 gEditLock;

s32 IsRecordTabAvailable(void *arg0, s32 arg1) {
    if (gEditLock == 0) {
        return 0;
    }
    if (gEditLock == 1) {
        return 1;
    }
    if (M2C_FIELD((M2C_FIELD(&gSaveManagerHigh, s32 *, 0xB2C) + arg1), u8 *, 0x3104) != 0) {
        return 1;
    }
    return 0;
}

