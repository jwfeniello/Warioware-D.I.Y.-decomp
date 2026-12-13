/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define __sinit_020b7478 main_020b7478_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gShelfHandlers target_020c1bf4
#define gShelfButtonLayouts target_020c1dbc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK gShelfHandlers;
extern M2C_UNK gShelfButtonLayouts;

void __sinit_020b7478(void) {
    M2C_FIELD(&gShelfButtonLayouts, Copy2 *, 0x18) = M2C_FIELD(&gShelfHandlers, const Copy2 *, 0x10);
    M2C_FIELD(&gShelfButtonLayouts, Copy2 *, 0x58) = M2C_FIELD(&gShelfHandlers, const Copy2 *, 0x68);
    M2C_FIELD(&gShelfButtonLayouts, Copy2 *, 0x98) = M2C_FIELD(&gShelfHandlers, const Copy2 *, 0x20);
    M2C_FIELD(&gShelfButtonLayouts, Copy2 *, 0xd8) = M2C_FIELD(&gShelfHandlers, const Copy2 *, 0x80);
    M2C_FIELD(&gShelfButtonLayouts, Copy2 *, 0x118) = M2C_FIELD(&gShelfHandlers, const Copy2 *, 0x30);
    M2C_FIELD(&gShelfButtonLayouts, Copy2 *, 0x198) = M2C_FIELD(&gShelfHandlers, const Copy2 *, 0x90);
    M2C_FIELD(&gShelfButtonLayouts, Copy2 *, 0x1d8) = M2C_FIELD(&gShelfHandlers, const Copy2 *, 0x8);
}

