/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HaltForever target_02094ec0
#define SendWirelessCommand30 target_020a0a8c
#define SetTouchCallbackLocked target_0209e740
#define CallWithZeroFlag3 target_0209ef90
#define SendWmCommand2 target_0209f050
#define CallWithOneFlag target_0209f218
#define SendRequestDefault target_020a080c
#define TailCall_0209fee0 target_020a0828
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


 HaltForever();
 target_020a0788();
 SendWirelessCommand30();
 target_0223fcd0();
 target_0223fd4c();
 target_02240cdc();
extern M2C_UNK (*target_022557c4)(M2C_UNK, M2C_UNK *, u16, u16);
extern s32 target_0224049c();
s32 SetTouchCallbackLocked();
s32 CallWithZeroFlag3();
s32 SendWmCommand2();
s32 CallWithOneFlag();
s32 SendRequestDefault();
s32 TailCall_0209fee0();
s32 target_02240440();
void target_0223ff1c();
void target_02240500();
void target_022409a8();
void target_02240a14();

void ov030_02240368_usa_m2c(void *arg0) {
    if (M2C_FIELD(arg0, u16 *, 2) != 0) {
        target_0223fd4c();
        return;
    }
    target_0223fcd0(1);
}

void ov030_02240528_usa_m2c(s32 arg0) {
    M2C_FIELD(M2C_FIELD(&target_022557c4, void **, 4), s32 *, 8) = arg0;
}

s32 ov030_02240550_usa_m2c(void) {
    return M2C_FIELD(M2C_FIELD(&target_022557c4, void **, 4), s32 *, 0x40);
}

void ov030_02240478_usa_m2c(void *arg0) {
    if (M2C_FIELD(arg0, u16 *, 2) != 0) {
        target_0223fd4c();
        return;
    }
    target_0223fcd0(1);
}

void ov030_02240500_usa_m2c(void *arg0) {
    if (M2C_FIELD(arg0, u16 *, 2) != 0) {
        target_0223fcd0(0xA);
        return;
    }
    target_0223fcd0(0);
}

u16 ov030_0224053c_usa_m2c(void) {
    return M2C_FIELD(M2C_FIELD(&target_022557c4, void **, 4), u16 *, 0x52);
}

s32 ov030_02240250_usa_m2c(void) {
    target_0223fcd0(6);
    if (SendRequestDefault(M2C_FIELD(&target_022557c4, s32 *, 4) + 0x1E00, 0xD) == 2) {
        return 1;
    }
    target_0223fd4c();
    return 0;
}

s32 ov030_0223feb8_usa_m2c(void) {
    if ((u32) (M2C_FIELD(M2C_FIELD(&target_022557c4, void **, 4), s32 *, 0x40) - 4) <= 2U) {
        return 1;
    }
    if (CallWithOneFlag(target_0223ff1c) != 2) {
        target_0223fd4c();
        return 0;
    }
    M2C_FIELD(M2C_FIELD(&target_022557c4, void **, 4), s16 *, 0x50) = 0;
    M2C_FIELD(M2C_FIELD(&target_022557c4, void **, 4), s16 *, 0x52) = 1;
    return 1;
}

void ov030_022404cc_usa_m2c(void *arg0) {
    if (M2C_FIELD(arg0, u16 *, 2) != 0) {
        target_0223fcd0(9);
        target_0223fd4c(M2C_FIELD(arg0, u16 *, 2));
        return;
    }
    target_0223fcd0(1);
}

s32 ov030_0224028c_usa_m2c(void) {
    if (TailCall_0209fee0(M2C_FIELD(&target_022557c4, s32 *, 4) + 0x1E00) == 2) {
        return 1;
    }
    target_0223fd4c();
    return 0;
}

void ov030_0224040c_usa_m2c(void *arg0) {
    if (M2C_FIELD(arg0, u16 *, 2) != 0) {
        target_0223fd4c();
        target_02240cdc();
        return;
    }
    if (target_02240440() != 0) {
        return;
    }
    target_0223fcd0(9);
}

void ov030_022407b0_usa_m2c(void (*arg0)(void *), u16 arg1) {
    SendWirelessCommand30(arg0, 3, 0x11, arg1, 0x1E);
}

s32 ov030_022409c8_usa_m2c(void) {
    target_0223fcd0(3);
    if (CallWithZeroFlag3(M2C_FIELD(&target_022557c4, s32 *, 4) + 0x80, target_02240a14, 2) == 2) {
        return 1;
    }
    target_0223fd4c();
    target_0223fcd0(0xA);
    return 0;
}

void ov030_022409a8_usa_m2c(void *arg0) {
    if (M2C_FIELD(arg0, u16 *, 2) != 8) {
        return;
    }
    target_0223fcd0(9);
    HaltForever();
}

void ov030_02240bdc_usa_m2c(s32 arg0) {
    M2C_FIELD(M2C_FIELD(&target_022557c4, void **, 4), s32 *, 0x4C) = arg0;
}

void ov030_02240cc0_usa_m2c(void) {
    if (target_0224049c() != 0) {
        return;
    }
    target_0223fcd0(0xA);
}

s32 ov030_02240de4_usa_m2c(void) {
    if (M2C_FIELD(M2C_FIELD(&target_022557c4, void **, 4), s32 *, 0x40) != 1) {
        HaltForever();
    }
    target_0223fcd0(3);
    if (SendWmCommand2(target_02240500) == 2) {
        return 1;
    }
    target_0223fcd0(9);
    return 0;
}

void ov030_02240bf0_usa_m2c(M2C_UNK arg0) {
    target_020a0788(M2C_FIELD(&target_022557c4, s32 *, 4) + 0x13E0, M2C_FIELD(&target_022557c4, s32 *, 4) + 0x1C00, arg0);
}

void ov030_02240a14_usa_m2c(void *arg0) {
    if (M2C_FIELD(arg0, u16 *, 2) != 0) {
        target_0223fd4c();
        target_0223fcd0(0xA);
        return;
    }
    if (SetTouchCallbackLocked(target_022409a8) != 0) {
        target_0223fd4c();
        target_0223fcd0(0xA);
        return;
    }
    target_0223fcd0(1);
}

