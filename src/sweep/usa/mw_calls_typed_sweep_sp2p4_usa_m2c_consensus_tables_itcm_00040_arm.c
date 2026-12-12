/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsMicrogameTimeUp itcm_01ffd2b8_usa_m2c_consensus_tables_sweep_sp2p4_array1
#define IsMicrogameEndDelayElapsed itcm_01ffd368_usa_m2c_consensus_tables_sweep_sp2p4_array1
#define _s32_div_f target_020b3f68
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern M2C_UNK target_020b7d0c;
s32 _s32_div_f(s32, s32);

s32 IsMicrogameTimeUp(void **arg0) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    u8 temp_r5;

    if ((M2C_FIELD(arg0, u8 *, 0x24) != 0) || (temp_r5 = M2C_FIELD(M2C_FIELD(arg0, void **, 0), u8 *, 0xE605), (temp_r5 == 2))) {
        temp_r0 = _s32_div_f(M2C_FIELD(arg0, s32 *, 0x30) * 2, 0xF);
        if ((s32) ((s32) (temp_r0 + ((u32) (temp_r0 >> 0xB) >> 0x14)) >> 0xC) >= 8) {
            temp_r0_2 = _s32_div_f(M2C_FIELD(arg0, s32 *, 0x2C) * 2, 0xF);
            if (!(((s32) (temp_r0_2 + ((u32) (temp_r0_2 >> 0xB) >> 0x14)) >> 0xC) & 0x1F)) {
                return 1;
            }
        }
        return 0;
    }
    temp_r0_3 = _s32_div_f(M2C_FIELD(arg0, s32 *, 0x2C) * 2, 0xF);
    if ((s32) *(u32 *)((u8 *)&target_020b7d0c + ((temp_r5 * 4))) <= (s32) ((s32) (temp_r0_3 + ((u32) (temp_r0_3 >> 0xB) >> 0x14)) >> 0xC)) {
        return 1;
    }
    return 0;
}

s32 IsMicrogameEndDelayElapsed(void *arg0) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    u8 temp_r5;

    if ((M2C_FIELD(arg0, u8 *, 0x24) != 0) || (temp_r5 = M2C_FIELD(M2C_FIELD(arg0, void **, 0), u8 *, 0xE605), (temp_r5 == 2))) {
        temp_r0 = _s32_div_f(M2C_FIELD(arg0, s32 *, 0x30) * 2, 0xF);
        if ((s32) ((s32) (temp_r0 + ((u32) (temp_r0 >> 0xB) >> 0x14)) >> 0xC) >= 8) {
            temp_r0_2 = _s32_div_f(M2C_FIELD(arg0, s32 *, 0x2C) * 2, 0xF);
            if ((((s32) (temp_r0_2 + ((u32) (temp_r0_2 >> 0xB) >> 0x14)) >> 0xC) & 0x1F) == 2) {
                return 1;
            }
        }
        return 0;
    }
    temp_r0_3 = _s32_div_f(M2C_FIELD(arg0, s32 *, 0x2C) * 2, 0xF);
    if ((s32) (*(u32 *)((u8 *)&target_020b7d0c + ((temp_r5 * 4))) + 2) <= (s32) ((s32) (temp_r0_3 + ((u32) (temp_r0_3 >> 0xB) >> 0x14)) >> 0xC)) {
        return 1;
    }
    return 0;
}

