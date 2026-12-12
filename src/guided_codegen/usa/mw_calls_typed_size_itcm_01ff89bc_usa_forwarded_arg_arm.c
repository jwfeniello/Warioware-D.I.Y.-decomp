/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetCanvasPixel itcm_01ff89bc_usa_forwarded_arg
#define GetTilePixelAddress target_020080c8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

u8 * GetTilePixelAddress();

void SetCanvasPixel(void *arg0, s32 arg1, s32 arg2, u8 arg3) {
    u8 temp_r1;
    volatile u8 *temp_r0;

    if (arg1 < (s32) M2C_FIELD(arg0, s32 *, 0x18)) {
        return;
    }
    if (arg1 >= (s32) M2C_FIELD(arg0, s32 *, 0x1C)) {
        return;
    }
    if (arg2 < (s32) M2C_FIELD(arg0, s32 *, 0x20)) {
        return;
    }
    if (arg2 >= (s32) M2C_FIELD(arg0, s32 *, 0x24)) {
        return;
    }
    temp_r0 = GetTilePixelAddress(arg0, arg1);
    if (M2C_FIELD(arg0, u16 *, 0x14) == 0) {
        temp_r1 = *temp_r0;
        if (arg1 & 1) {
            *temp_r0 = (temp_r1 & 0xF) + (arg3 * 0x10);
        } else {
            *temp_r0 = (temp_r1 & 0xF0) + arg3;
        }
        return;
    }
    *temp_r0 = arg3;
}
