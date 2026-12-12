/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsValidArchiveHeader main_0202da58_usa_m2c_sweep_sp2p4_byte
#define gCreationMagic target_020b7d00
#define strncmp target_020ab684
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern M2C_UNK gCreationMagic;
s32 strncmp();

s32 IsValidArchiveHeader(void *arg0) {
    if (strncmp(((void *)arg0) + 8, &gCreationMagic, 8) != 0) {
        return 0;
    }
    if ((u32) M2C_FIELD(arg0, u16 *, 0) <= 0x10U) {
        return 0;
    }
    if ((u32) M2C_FIELD(arg0, u16 *, 2) > 0x10U) {
        return 1;
    }
    return 0;
}

