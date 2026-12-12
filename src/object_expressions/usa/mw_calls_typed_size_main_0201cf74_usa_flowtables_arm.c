/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MarkChannelRequestBit main_0201cf74_usa_flowtables
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

void MarkChannelRequestBit(s32 *arg0, u8 arg1, s32 arg2) {
    u32 var_lr;
    void *temp_ip;

    for (var_lr = 0; var_lr < 0x10U; var_lr += 1) {
    temp_ip = M2C_FIELD(&arg0[var_lr], void **, 0x16D4);
    if ((temp_ip != NULL) && (arg1 == M2C_FIELD(temp_ip, s32 *, 0x2C)) && (arg2 == M2C_FIELD(temp_ip, s32 *, 0x30))) {
        M2C_FIELD(temp_ip, s32 *, 0x24) = (s32) (M2C_FIELD(temp_ip, s32 *, 0x24) | (1 << arg1));
        return;
    }
    }
    return;
}

