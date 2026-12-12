/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AllocChannelBufferAligned main_0201e23c_usa_m2c_stackargs_sweep_sp2p4_natural
#define CallChannelFreeCallback main_0201e2ac_usa_m2c_stackargs_sweep_sp2p4_natural
#define MemCopyWrapper target_0201856c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

void MemCopyWrapper(s32);

s32 AllocChannelBufferAligned(void *arg0, s32 arg1) {
    s32 (*temp_r1)(s32);
    s32 var_r4;

    var_r4 = 0;
    if (M2C_FIELD(arg0, s32 (**)(s32), 4) == NULL) {
        MemCopyWrapper(0x176A);
    }
    temp_r1 = M2C_FIELD(arg0, s32 (**)(s32), 4);
    if (temp_r1 != NULL) {
        var_r4 = temp_r1(arg1);
    }
    if (var_r4 == 0) {
        MemCopyWrapper(0x176D);
    }
    if (var_r4 & 0x1F) {
        MemCopyWrapper(0x176E);
    }
    return var_r4;
}

void CallChannelFreeCallback(void *arg0, s32 arg1) {
    M2C_UNK (*temp_r1)(s32);

    if (M2C_FIELD(arg0, M2C_UNK (**)(s32), 8) == NULL) {
        MemCopyWrapper(0x1774);
    }
    if (arg1 == 0) {
        MemCopyWrapper(0x1775);
    }
    temp_r1 = M2C_FIELD(arg0, M2C_UNK (**)(s32), 8);
    if ((temp_r1 != NULL) && (arg1 != 0)) {
        temp_r1(arg1);
    }
}

