/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartCardRead main_02003378_usa_refined
#define SendCardReadCommand target_020030c8
#define WaitCardReadStatus target_02003274
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern M2C_UNK target_020c94a8;
extern s32 SendCardReadCommand();
extern s32 WaitCardReadStatus();

s32 StartCardRead(u32 arg0) {
    if (M2C_FIELD(&target_020c94a8, s32 *, 0x3C) == 1) {
        return 1;
    }
    if ((s32) SendCardReadCommand(arg0, M2C_FIELD(&target_020c94a8, s32 *, 0x44)) == 0) {
        return 0;
    }
    M2C_FIELD(&target_020c94a8, s32 *, 0x3C) = 1;
    M2C_FIELD(&target_020c94a8, u32 *, 8) = arg0;
    return WaitCardReadStatus(-1);
}

