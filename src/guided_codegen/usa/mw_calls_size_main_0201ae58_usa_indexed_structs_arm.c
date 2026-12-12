/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetChannelSlotEntry main_0201ae58_usa_indexed_structs
#define MemCopyAsm target_020956d8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 MemCopyAsm();

void SetChannelSlotEntry(u8 *arg0, u32 arg1, u8 arg2, u16 arg3, s32 arg4) {
    u8 *temp_r4;
    s32 temp_ip;
    s8 var_r5;
    u32 temp_r2;
    void *temp_r1;

    if (arg1 >= 0x10U) {
        return;
    }
    temp_ip = arg1 * 0xC;
    temp_r4 = arg0 + 0x1520;
    var_r5 = 1;
    if ((arg2 == *(temp_r4 + temp_ip)) && (arg3 == M2C_FIELD((arg0 + temp_ip), u16 *, 0x1522))) {
        var_r5 = 0;
    }
    temp_r1 = arg0 + temp_ip;
    M2C_FIELD(temp_r1, s8 *, 0x1529) = var_r5;
    *(temp_r4 + temp_ip) = arg2;
    M2C_FIELD(temp_r1, u16 *, 0x1522) = arg3;
    M2C_FIELD(temp_r1, s8 *, 0x1528) = 1;
    temp_r2 = M2C_FIELD(arg0, u32 *, 8);
    if ((temp_r2 != 0) && (arg4 != 0)) {
        MemCopyAsm(arg4, M2C_FIELD(temp_r1, u32 *, 0x1524), temp_r2, arg3);
    }
}
