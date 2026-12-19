/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitTransferConfig main_02020b98_usa_m2c_sweep_sp2p4_byte
#define gTransferEmptyString target_020c0b4c
#define SetTransferConfigName target_02020c24
#define MemClear target_020b68d0
#define gTransferEmptyName target_020c0b50
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 SetTransferConfigName();
 MemClear();
extern M2C_UNK gTransferEmptyString;
extern M2C_UNK gTransferEmptyName;

void * InitTransferConfig(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0x10;
    M2C_FIELD(arg0, s32 *, 0xC) = 1;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, s32 *, 0x18) = 0;
    M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0x20) = &gTransferEmptyString;
    M2C_FIELD(arg0, M2C_UNK **, 0x24) = &gTransferEmptyString;
    MemClear(((void *)arg0) + 0x28, 0x34);
    M2C_FIELD(arg0, s16 *, 0x5C) = 3;
    M2C_FIELD(arg0, s16 *, 0x5E) = 0x14;
    M2C_FIELD(arg0, s32 *, 0x60) = 0;
    M2C_FIELD(arg0, s32 *, 0x64) = 0;
    M2C_FIELD(arg0, s32 *, 0x68) = 0;
    M2C_FIELD(arg0, s8 *, 0x6C) = 0;
    SetTransferConfigName(arg0, &gTransferEmptyName);
    return arg0;
}

