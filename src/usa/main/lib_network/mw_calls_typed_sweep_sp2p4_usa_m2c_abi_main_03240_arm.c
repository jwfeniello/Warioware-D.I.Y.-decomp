/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CPS_SetSsl main_02082be8_usa_m2c_abi_sweep_sp2p4_natural
#define KeepVersionText target_02000b98
#define OSi_ThreadInfo target_021d4680
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

M2C_UNK KeepVersionText();
extern M2C_UNK OSi_ThreadInfo;

void CPS_SetSsl(s8 arg0) {
    void *temp_r0;

    KeepVersionText(0x02000C00);
    temp_r0 = M2C_FIELD(M2C_FIELD(&OSi_ThreadInfo, void **, 4), void **, 0xA4);
    if (temp_r0 != NULL) {
        M2C_FIELD(temp_r0, s8 *, 9) = arg0;
    }
}

