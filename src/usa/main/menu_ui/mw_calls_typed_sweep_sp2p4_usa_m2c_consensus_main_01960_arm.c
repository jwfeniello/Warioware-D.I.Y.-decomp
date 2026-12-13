/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearTextRowBuffer main_0204645c_usa_m2c_consensus_sweep_sp2p4_byte
#define MemFill32 target_02095568
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

void MemFill32(s32, void *, u32);

void ClearTextRowBuffer(void *arg0) {
    MemFill32(0, (void *) ((M2C_FIELD(arg0, u8 *, 0xCB) * 0x180) + (s32) (((void *)arg0) + 0xD8)), 0x180U);
}

