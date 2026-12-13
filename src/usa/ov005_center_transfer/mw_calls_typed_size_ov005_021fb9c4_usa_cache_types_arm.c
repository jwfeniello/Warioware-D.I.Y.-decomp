/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawTransferModeTilemap ov005_021fb9c4_usa_cache_types
#define CopyTilemapRectangle target_0200906c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern M2C_UNK target_021a0b0c;
extern u8 target_022039cc;
void CopyTilemapRectangle(void *, s32, s32, u32, u32, void *, s32, s32);

void DrawTransferModeTilemap(void *arg0) {
    s32 outgoing_c;
    s32 outgoing_8;
    void *outgoing_4;
    u32 outgoing_0;
    union { u8 value; u8 bytes[12]; } sp10;
    unsigned int var_r2;
    u8 *var_r3;
    u8 *var_ip;
    u8 temp_r1;
    u8 temp_r2;

    var_ip = &target_022039cc;
    var_r3 = &sp10.value;
    var_r2 = 0xC;
    do {
        temp_r1 = *var_ip;
        var_r2 -= 1;
        var_ip += 1;
        *var_r3 = temp_r1;
        var_r3 += 1;
    } while (var_r2 != 0);
    temp_r2 = (&sp10.value)[M2C_FIELD(arg0, s32 *, 0x28D50)];
    if (temp_r2 != 0xFF) {
        outgoing_0 = 3;
        outgoing_4 = arg0 + 0x28B38;
        outgoing_8 = 5;
        outgoing_c = temp_r2 * 3;
        CopyTilemapRectangle(&target_021a0b0c, 5, 4, 0x16U, outgoing_0, outgoing_4, outgoing_8, outgoing_c);
    }
}
