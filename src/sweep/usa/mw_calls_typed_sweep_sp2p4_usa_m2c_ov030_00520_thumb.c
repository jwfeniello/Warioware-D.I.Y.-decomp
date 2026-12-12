/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Fill16 target_020954c8
#define MemCopyAsm target_020956d8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 Fill16();
 MemCopyAsm();
 target_02225071();

void ov030_022250fc_usa_m2c_sweep_sp2p4_byte(s32 *arg0, s32 *arg1) {
    Fill16(0, ((void *)arg1) + 0xC, 0x20);
    M2C_FIELD(arg1, u16 *, 0xA) = (u16) *arg0;
    MemCopyAsm(((void *)arg0) + 4, ((void *)arg1) + 0xC, M2C_FIELD(arg1, u16 *, 0xA));
}

void ov030_02225120_usa_m2c_sweep_sp2p4_byte(s32 *arg0, s32 *arg1, s32 arg2) {
    *arg0 = arg2;
    target_02225071(arg1, ((void *)arg0) + 4);
}

