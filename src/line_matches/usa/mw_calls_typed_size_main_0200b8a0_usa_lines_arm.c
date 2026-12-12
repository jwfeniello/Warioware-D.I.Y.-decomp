/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleResourceChunk1A main_0200b8a0_usa_lines
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

void HandleResourceChunk1A(s32 arg0, void *arg1) {
    u16 temp_r0_3;
    u8 temp_r0;
    u8 temp_r0_2;
    void *temp_r2;
    void *temp_r3;

    if (arg0 != 0x1A) {
        return;
    }
    temp_r2 = M2C_FIELD(arg1, void **, 0x10);
    M2C_FIELD(arg1, void **, 0x10) = (void *) ((temp_r2 + M2C_FIELD(temp_r2, u8 *, 0)) - 1);
    temp_r0 = M2C_FIELD(temp_r2, u8 *, 1);
    switch (temp_r0) {
    case 0xFE:
        return;
    case 0xFF:
        if (M2C_FIELD(temp_r2, u8 *, 2) != 0) {
            return;
        }
        temp_r0_2 = M2C_FIELD(temp_r2, u8 *, 4);
        switch (temp_r0_2) {
        default:
            break;
        case 0:
            M2C_FIELD(arg1, s32 *, 0x1C) = 1;
            return;
        case 1:
            M2C_FIELD(arg1, s32 *, 0x1C) = 2;
            return;
        case 2:
            M2C_FIELD(arg1, s32 *, 0x1C) = 9;
            return;
        case 3:
            M2C_FIELD(arg1, s32 *, 0x1C) = 0xA;
            return;
        case 4:
            M2C_FIELD(arg1, s32 *, 0x1C) = 0xB;
            return;
        case 5:
            M2C_FIELD(arg1, s32 *, 0x1C) = 0xC;
            return;
        case 6:
            M2C_FIELD(arg1, s32 *, 0x1C) = 0xD;
            return;
        case 7:
            M2C_FIELD(arg1, s32 *, 0x1C) = 0xE;
            return;
        }
        break;
    case 0x1:
        temp_r3 = M2C_FIELD(arg1, void **, 0x20);
        if (temp_r3 == NULL) {
            return;
        }
        temp_r0_3 = M2C_FIELD(temp_r2, u8 *, 2) | (M2C_FIELD(temp_r2, u8 *, 3) << 8);
        switch ((s32) temp_r0_3) {
        case 0:
        case 1:
        case 18:
            M2C_FIELD(temp_r3, u16 *, 0) = temp_r0_3;
            M2C_FIELD(temp_r3, s8 *, 0x24) = 0;
            return;
        case 4:
            M2C_FIELD(temp_r3, u16 *, 0) = temp_r0_3;
            M2C_FIELD(temp_r3, s8 *, 0x24) = 1;
            return;
        }
        break;
    }
}

