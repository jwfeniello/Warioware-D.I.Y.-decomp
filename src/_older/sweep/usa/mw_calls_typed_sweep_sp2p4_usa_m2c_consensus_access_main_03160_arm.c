/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CPS_SocGetLength main_0207e8f0_usa_m2c_consensus_access_sweep_sp2p4_calls
#define OSi_ThreadInfo target_021d4680
#define CPSi_SslGetLength target_02082980
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

extern M2C_UNK OSi_ThreadInfo;
s32 CPSi_SslGetLength();

s32 CPS_SocGetLength(void) {
    s32 temp_r1;
    u8 temp_r0_2;
    void *temp_r0;

    temp_r0 = M2C_FIELD(M2C_FIELD(&OSi_ThreadInfo, void **, 4), void **, 0xA4);
    if (temp_r0 != NULL) {
        if (M2C_FIELD(temp_r0, u8 *, 9) != 0) {
            return CPSi_SslGetLength(temp_r0);
        }
        temp_r1 = M2C_FIELD(temp_r0, s32 *, 0x44);
        if ((temp_r1 != 0) || (temp_r0_2 = M2C_FIELD(temp_r0, u8 *, 8), (temp_r0_2 == 4)) || ((u32) (u8) (temp_r0_2 + 0xF6) <= 1U)) {
            return temp_r1;
        }
        return -1;
    }
    return 0;
}

