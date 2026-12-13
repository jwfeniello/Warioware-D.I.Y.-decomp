/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GenerateRecordCodeChars main_0202dba0_usa_m2c_stackargs_sweep_sp2p4_natural
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned long long u64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))

extern u64 target_020b3f68_pair();

void GenerateRecordCodeChars(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xCF) = 0x6F;
    M2C_FIELD(arg0, s8 *, 0xD0) = (s8) (SECOND_REG(target_020b3f68_pair(M2C_FIELD(arg0, u8 *, 0x37) + (M2C_FIELD(arg0, u8 *, 0x35) + M2C_FIELD(arg0, u8 *, 0x36)), 0x1A)) + 0x61);
    M2C_FIELD(arg0, s8 *, 0xD1) = (s8) (SECOND_REG(target_020b3f68_pair(M2C_FIELD(arg0, u8 *, 0x3A) + (M2C_FIELD(arg0, u8 *, 0x38) + M2C_FIELD(arg0, u8 *, 0x39)), 0x1A)) + 0x61);
    M2C_FIELD(arg0, s8 *, 0xD2) = (s8) (SECOND_REG(target_020b3f68_pair(M2C_FIELD(arg0, u8 *, 0x3D) + (M2C_FIELD(arg0, u8 *, 0x3B) + M2C_FIELD(arg0, u8 *, 0x3C)), 0x1A)) + 0x61);
}

