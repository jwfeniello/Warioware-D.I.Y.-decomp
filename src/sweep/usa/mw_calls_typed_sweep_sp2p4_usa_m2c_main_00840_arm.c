/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetChannelPeerInfo main_0201dfa8_usa_m2c_sweep_sp2p4_byte
#define MemCopyWrapper target_0201856c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 MemCopyWrapper();

s32 GetChannelPeerInfo(void *arg0, u32 arg1) {
    s32 temp_r1;

    if (arg1 >= 4U) {
        MemCopyWrapper(0x16BA);
    }
    if (arg1 < (u32) M2C_FIELD(arg0, u8 *, 0x25)) {
        temp_r1 = (arg1 * 0xC4) + (s32) (((void *)arg0) + 0x1C94);
        if ((u32) M2C_FIELD(temp_r1, u16 *, 0xC0) > 0x3CU) {
            return temp_r1 + 0x54;
        }
    }
    return 0;
}

