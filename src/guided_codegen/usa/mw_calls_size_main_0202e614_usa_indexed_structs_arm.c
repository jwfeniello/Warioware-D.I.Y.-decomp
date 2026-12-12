/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetRecordSubEntry main_0202e614_usa_indexed_structs
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

s32 GetRecordSubEntry(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_ip;

    if ((arg1 < 0) || (arg1 >= 4)) {
        return -1;
    }
    if ((arg2 < 0) || (arg2 >= 4)) {
        return -1;
    }
    temp_ip = (arg1 * 0x1C) + arg0;
    if (arg2 >= (s32) M2C_FIELD(temp_ip, u8 *, 0x16)) {
        return -1;
    }
    return M2C_FIELD((temp_ip + arg2), u8 *, 0x17);
}
