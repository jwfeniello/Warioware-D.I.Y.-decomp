/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AllocateTileBuffer main_02008d08_usa_value_layout
#define AllocWithFlags target_02002730
#define ReleaseTileBuffer target_02008dec
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

u32 * AllocWithFlags();
void ReleaseTileBuffer();

void AllocateTileBuffer(void *arg0, u32 arg1) {
    s32 var_r3;

    ReleaseTileBuffer();
    switch (arg1) {
    case 6:
    default:
        break;
    case 0:
        M2C_FIELD(arg0, u16 *, 0xA) = 0x10U;
        M2C_FIELD(arg0, u16 *, 0xC) = 0x10U;
        break;
    case 1:
        M2C_FIELD(arg0, u16 *, 0xA) = 0x20U;
        M2C_FIELD(arg0, u16 *, 0xC) = 0x20U;
        break;
    case 2:
        M2C_FIELD(arg0, u16 *, 0xA) = 0x20U;
        M2C_FIELD(arg0, u16 *, 0xC) = 0x40U;
        break;
    case 3:
        M2C_FIELD(arg0, u16 *, 0xA) = 0x40U;
        M2C_FIELD(arg0, u16 *, 0xC) = 0x20U;
        break;
    case 4:
        M2C_FIELD(arg0, u16 *, 0xA) = 0x40U;
        M2C_FIELD(arg0, u16 *, 0xC) = 0x40U;
        break;
    case 5:
        M2C_FIELD(arg0, u16 *, 0xA) = 0x80U;
        M2C_FIELD(arg0, u16 *, 0xC) = 0x80U;
        break;
    }
    if (M2C_FIELD(arg0, u16 *, 0xE) == 1) {
        var_r3 = 1;
    } else {
        var_r3 = 2;
    }
    s32 first=M2C_FIELD(arg0, u16 *, 0xA)*M2C_FIELD(arg0, u16 *, 0xC); s32 area=first*var_r3;
    M2C_FIELD(arg0, s16 *, 8) = (u16) (area);
    M2C_FIELD(arg0, u32 **, 4) = AllocWithFlags((u32) M2C_FIELD(arg0, u16 *, 8), 0);
}
