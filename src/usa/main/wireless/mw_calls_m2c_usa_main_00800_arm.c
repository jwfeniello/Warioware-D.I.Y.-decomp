/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetPacketType main_0201d344_usa_m2c
#define GetPacketHighByte main_0201d360_usa_m2c
#define ByteSwap16 target_02019234
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

u16 ByteSwap16();

s32 GetPacketType(u16 *arg0, s32 arg1) {
    u16 var_r0;

    var_r0 = *arg0;
    if (arg1 != 0) {
        var_r0 = ByteSwap16();
    }
    return var_r0 & 0xF;
}

u8 GetPacketHighByte(u16 *arg0, s32 arg1) {
    u16 var_r0;

    var_r0 = *arg0;
    if (arg1 != 0) {
        var_r0 = ByteSwap16();
    }
    return (u8) ((s32) var_r0 >> 8);
}

