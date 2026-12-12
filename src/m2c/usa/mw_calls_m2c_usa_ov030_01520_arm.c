/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearIrqFlag_021d45a2 target_02090db0
#define ClearIrqFlag_021d45a4 target_02090dc4
#define ClearIrqFlag_021d45b2 target_02090e84
#define ClearIrqFlag_021d45b4 target_02090e98
#define GX_SetBankForBG target_0208ff8c
#define GX_SetBankForOBJ target_0209021c
#define GX_SetBankForBGExtPltt target_0209036c
#define GX_SetBankForOBJExtPltt target_0209046c
#define GX_SetBankForTex target_02090518
#define GX_SetBankForTexPltt target_020906f0
#define GX_SetBankForLCDC target_020909b8
#define GX_SetBankForSubBG target_020909d8
#define GX_SetBankForSubOBJ target_02090a80
#define GX_SetBankForSubBGExtPltt target_02090af0
#define GX_SetBankForSubOBJExtPltt target_02090b70
#define OS_SetIrqFunction target_0209264c
#define SetIrqEnableMask target_020927f0
#define EnableIrqMask target_0209281c
#define SetIrqFlags target_0209287c
#define EnableIrq target_02094b58
#define DisableMainDisplayCaptureAlt target_02090dd8
#define DisableMainExtPaletteAlt target_02090dfc
#define ClearIrqFlag_021d45a8 target_02090e20
#define ClearIrqFlag_021d45aa target_02090e34
#define ClearIrqFlag_021d45ac target_02090e48
#define ClearIrqFlag_021d45a6 target_02090e5c
#define ClearIrqFlag_021d45a0 target_02090e70
#define DisableSubObjExtPaletteAlt target_02090eac
#define DisableSubBgExtPaletteAlt target_02090ed4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))


 GX_SetBankForBG();
 GX_SetBankForOBJ();
 GX_SetBankForBGExtPltt();
 GX_SetBankForOBJExtPltt();
 GX_SetBankForTex();
 GX_SetBankForTexPltt();
 target_020907d8();
 target_0209090c();
 GX_SetBankForLCDC();
 GX_SetBankForSubBG();
 GX_SetBankForSubOBJ();
 GX_SetBankForSubBGExtPltt();
 GX_SetBankForSubOBJExtPltt();
 ClearIrqFlag_021d45a2();
 ClearIrqFlag_021d45a4();
 ClearIrqFlag_021d45b2();
 ClearIrqFlag_021d45b4();
 OS_SetIrqFunction();
 SetIrqEnableMask();
 EnableIrqMask();
 SetIrqFlags();
 EnableIrq();
 target_02244240();
 target_022448b4();
 target_02244ad0();
extern M2C_UNK target_02255804;
extern M2C_UNK target_02255814;
extern M2C_UNK target_027e0000;
extern u8 target_022557ec;
s32 DisableMainDisplayCaptureAlt();
s32 DisableMainExtPaletteAlt();
s32 ClearIrqFlag_021d45a8();
s32 ClearIrqFlag_021d45aa();
s32 ClearIrqFlag_021d45ac();
s32 ClearIrqFlag_021d45a6();
s32 ClearIrqFlag_021d45a0();
s32 DisableSubObjExtPaletteAlt();
s32 DisableSubBgExtPaletteAlt();
s32 target_020926d4();
void target_02244198();

s32 ov030_02243d3c_usa_m2c(s32 arg0) {
    if (((s32) (*(u16 *)0x027FFFA8 & 0x8000) >> 0xF) != 0) {
        return 0;
    }
    if (arg0 == (arg0 & M2C_FIELD(M2C_FIELD(&target_022557ec, void **, 4), u16 *, 0x36))) {
        return 1;
    }
    return 0;
}

s32 ov030_02243cfc_usa_m2c(s32 arg0) {
    if (((s32) (*(u16 *)0x027FFFA8 & 0x8000) >> 0xF) != 0) {
        return 0;
    }
    if (arg0 == (arg0 & M2C_FIELD(M2C_FIELD(&target_022557ec, void **, 4), u16 *, 0x34))) {
        return 1;
    }
    return 0;
}

s32 ov030_02243cbc_usa_m2c(s32 arg0) {
    if (((s32) (*(u16 *)0x027FFFA8 & 0x8000) >> 0xF) != 0) {
        return 0;
    }
    if (arg0 == (arg0 & M2C_FIELD(M2C_FIELD(&target_022557ec, void **, 4), u16 *, 0x32))) {
        return 1;
    }
    return 0;
}

s32 ov030_02243e04_usa_m2c(u16 *arg0) {
    u16 temp_r2;
    u16 temp_r2_2;

    if (((s32) (*(u16 *)0x027FFFA8 & 0x8000) >> 0xF) != 0) {
        return 0;
    }
    if (((u32) (M2C_FIELD(M2C_FIELD(&target_022557ec, void **, 4), u8 *, 0x38) << 0x1E) >> 0x1F) == 0) {
        return 0;
    }
    temp_r2 = M2C_FIELD(M2C_FIELD(&target_022557ec, void **, 4), u16 *, 0x28);
    if ((u32) M2C_FIELD(arg0, u16 *, 0) > (u32) temp_r2) {
        return 0;
    }
    if ((u32) M2C_FIELD(arg0, u16 *, 4) < (u32) temp_r2) {
        return 0;
    }
    temp_r2_2 = M2C_FIELD(M2C_FIELD(&target_022557ec, void **, 4), u16 *, 0x2A);
    if ((u32) M2C_FIELD(arg0, u16 *, 2) > (u32) temp_r2_2) {
        return 0;
    }
    if ((u32) M2C_FIELD(arg0, u16 *, 6) >= (u32) temp_r2_2) {
        return 1;
    }
    return 0;
}

s32 ov030_02243d7c_usa_m2c(void *arg0) {
    u16 temp_r2;
    u16 temp_r2_2;

    if (((s32) (*(u16 *)0x027FFFA8 & 0x8000) >> 0xF) != 0) {
        return 0;
    }
    if (((u32) (M2C_FIELD(M2C_FIELD(&target_022557ec, void **, 4), u8 *, 0x38) << 0x1F) >> 0x1F) == 0) {
        return 0;
    }
    temp_r2 = M2C_FIELD(M2C_FIELD(&target_022557ec, void **, 4), u16 *, 0x28);
    if ((u32) M2C_FIELD(arg0, u16 *, 0) > (u32) temp_r2) {
        return 0;
    }
    if ((u32) M2C_FIELD(arg0, u16 *, 4) < (u32) temp_r2) {
        return 0;
    }
    temp_r2_2 = M2C_FIELD(M2C_FIELD(&target_022557ec, void **, 4), u16 *, 0x2A);
    if ((u32) M2C_FIELD(arg0, u16 *, 2) > (u32) temp_r2_2) {
        return 0;
    }
    if ((u32) M2C_FIELD(arg0, u16 *, 6) >= (u32) temp_r2_2) {
        return 1;
    }
    return 0;
}

s32 ov030_02243e8c_usa_m2c(void *arg0) {
    u16 temp_r2;
    u16 temp_r2_2;

    if (((s32) (*(u16 *)0x027FFFA8 & 0x8000) >> 0xF) != 0) {
        return 0;
    }
    if (((u32) (M2C_FIELD(M2C_FIELD(&target_022557ec, void **, 4), u8 *, 0x38) << 0x1D) >> 0x1F) == 0) {
        return 0;
    }
    temp_r2 = M2C_FIELD(M2C_FIELD(&target_022557ec, void **, 4), u16 *, 0x28);
    if ((u32) M2C_FIELD(arg0, u16 *, 0) > (u32) temp_r2) {
        return 0;
    }
    if ((u32) M2C_FIELD(arg0, u16 *, 4) < (u32) temp_r2) {
        return 0;
    }
    temp_r2_2 = M2C_FIELD(M2C_FIELD(&target_022557ec, void **, 4), u16 *, 0x2A);
    if ((u32) M2C_FIELD(arg0, u16 *, 2) > (u32) temp_r2_2) {
        return 0;
    }
    if ((u32) M2C_FIELD(arg0, u16 *, 6) >= (u32) temp_r2_2) {
        return 1;
    }
    return 0;
}

s32 ov030_02243f14_usa_m2c(void *arg0) {
    u16 temp_r2;
    u16 temp_r2_2;

    if (((s32) (*(u16 *)0x027FFFA8 & 0x8000) >> 0xF) != 0) {
        return 0;
    }
    if (((u32) (M2C_FIELD(M2C_FIELD(&target_022557ec, void **, 4), u8 *, 0x38) << 0x1C) >> 0x1F) == 0) {
        return 0;
    }
    temp_r2 = M2C_FIELD(M2C_FIELD(&target_022557ec, void **, 4), u16 *, 0x28);
    if ((u32) M2C_FIELD(arg0, u16 *, 0) > (u32) temp_r2) {
        return 0;
    }
    if ((u32) M2C_FIELD(arg0, u16 *, 4) < (u32) temp_r2) {
        return 0;
    }
    temp_r2_2 = M2C_FIELD(M2C_FIELD(&target_022557ec, void **, 4), u16 *, 0x2A);
    if ((u32) M2C_FIELD(arg0, u16 *, 2) > (u32) temp_r2_2) {
        return 0;
    }
    if ((u32) M2C_FIELD(arg0, u16 *, 6) >= (u32) temp_r2_2) {
        return 1;
    }
    return 0;
}

void ov030_02244280_usa_m2c(void *arg0) {
    target_02244240(M2C_FIELD(arg0, M2C_UNK **, 4));
}

void ov030_02244270_usa_m2c(s32 arg0) {
    target_02244240(arg0 + 8);
}

void ov030_02244198_usa_m2c(void) {
    target_02244ad0(1);
    M2C_FIELD(&target_027e0000, s32 *, 0x3FF8) = (s32) (M2C_FIELD(&target_027e0000, s32 *, 0x3FF8) | 1);
}

void ov030_02244710_usa_m2c(void) {
    M2C_FIELD(&target_02255814, s32 *, 0) = ClearIrqFlag_021d45a2();
    M2C_FIELD(&target_02255814, s32 *, 4) = ClearIrqFlag_021d45a4();
    M2C_FIELD(&target_02255814, s32 *, 8) = DisableMainDisplayCaptureAlt();
    M2C_FIELD(&target_02255814, s32 *, 0xC) = DisableMainExtPaletteAlt();
    M2C_FIELD(&target_02255814, s32 *, 0x10) = ClearIrqFlag_021d45a8();
    M2C_FIELD(&target_02255814, s32 *, 0x14) = ClearIrqFlag_021d45aa();
    M2C_FIELD(&target_02255814, s32 *, 0x18) = ClearIrqFlag_021d45ac();
    M2C_FIELD(&target_02255814, s32 *, 0x1C) = ClearIrqFlag_021d45b2();
    M2C_FIELD(&target_02255814, s32 *, 0x20) = ClearIrqFlag_021d45b4();
    M2C_FIELD(&target_02255814, s32 *, 0x24) = DisableSubObjExtPaletteAlt();
    M2C_FIELD(&target_02255814, s32 *, 0x28) = DisableSubBgExtPaletteAlt();
    M2C_FIELD(&target_02255814, s32 *, 0x2C) = ClearIrqFlag_021d45a6();
    M2C_FIELD(&target_02255814, s32 *, 0x30) = ClearIrqFlag_021d45a0();
    target_0209090c(M2C_FIELD(&target_02255814, s32 *, 0x2C));
    target_022448b4();
}

void ov030_022447c4_usa_m2c(void) {
    ClearIrqFlag_021d45a2();
    ClearIrqFlag_021d45a4();
    ClearIrqFlag_021d45b2();
    ClearIrqFlag_021d45b4();
    target_022448b4();
    GX_SetBankForBG(M2C_FIELD(&target_02255814, s32 *, 0));
    GX_SetBankForOBJ(M2C_FIELD(&target_02255814, s32 *, 4));
    GX_SetBankForBGExtPltt(M2C_FIELD(&target_02255814, s32 *, 8));
    GX_SetBankForOBJExtPltt(M2C_FIELD(&target_02255814, s32 *, 0xC));
    GX_SetBankForTex(M2C_FIELD(&target_02255814, s32 *, 0x10));
    GX_SetBankForTexPltt(M2C_FIELD(&target_02255814, s32 *, 0x14));
    target_020907d8(M2C_FIELD(&target_02255814, s32 *, 0x18));
    GX_SetBankForSubBG(M2C_FIELD(&target_02255814, s32 *, 0x1C));
    GX_SetBankForSubOBJ(M2C_FIELD(&target_02255814, s32 *, 0x20));
    GX_SetBankForSubBGExtPltt(M2C_FIELD(&target_02255814, s32 *, 0x24));
    GX_SetBankForSubOBJExtPltt(M2C_FIELD(&target_02255814, s32 *, 0x28));
    GX_SetBankForLCDC(M2C_FIELD(&target_02255814, s32 *, 0x30));
    M2C_FIELD((void *)0x04000050, s16 *, 0) = 0;
    M2C_FIELD((void *)0x04000050, s16 *, 0x1000) = 0;
    M2C_FIELD((void *)0x04000050, s32 *, -0x40) = 0;
    M2C_FIELD((void *)0x04000050, s32 *, -0x3C) = 0;
    M2C_FIELD((void *)0x04000050, s32 *, -0x38) = 0;
    M2C_FIELD((void *)0x04000050, s32 *, -0x34) = 0;
    M2C_FIELD((void *)0x04000050, s32 *, 0xFC0) = 0;
    M2C_FIELD((void *)0x04001014, s32 *, 0) = 0;
    M2C_FIELD((void *)0x04001014, s32 *, 4) = 0;
    M2C_FIELD((void *)0x04001014, s32 *, 8) = 0;
}

void ov030_022440e8_usa_m2c(void) {
    u16 temp_r1;

    M2C_FIELD(&target_02255804, s32 *, 4) = (s32) *(s32 *)0x04000210;
    SetIrqEnableMask(0x40018);
    EnableIrqMask(1);
    M2C_FIELD(&target_02255804, s32 *, 0) = target_020926d4(1);
    OS_SetIrqFunction(1, target_02244198);
    SetIrqFlags(1);
    temp_r1 = *(u16 *)0x04000208;
    *(u16 *)0x04000208 = 1;
    EnableIrq(1, temp_r1);
}

