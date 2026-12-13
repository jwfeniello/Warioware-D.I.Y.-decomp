/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MemCopyAsm target_020956d8
#define WirelessStartWithCallback target_0209f018
#define SendWmCommand2 target_0209f050
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 MemCopyAsm();
 target_0209e85c();
 target_020a6238();
 target_02214570();
 target_0223d040();
extern void *target_022557a4;
extern void *target_022557a8;
s32 WirelessStartWithCallback();
s32 SendWmCommand2();
s32 target_0209f354();
void * target_022438b4();
void target_0223c348();

/* Older version, not used by the build: the current source of this function is src/typed/usa/mw_calls_typed_ov030_usa_480_1_arm.c. */
s32 ov030_0223c21c_usa_m2c_sweep_sp2p4_natural(void) {
    if (target_0209f354(target_0223c348, target_022557a4 + 0x1648) == 2) {
        return 1;
    }
    return 0;
}

s32 ov030_0223c250_usa_m2c_sweep_sp2p4_natural(void) {
    M2C_FIELD(target_022557a4, s8 *, 0x1E5C) = 1;
    target_0209e85c(target_022557a4 + 0x168C);
    if (M2C_FIELD(target_022557a4, u16 *, 0x168C) != 2) {
        if (WirelessStartWithCallback(target_0223c348) != 2) {
            return 0;
        }
        do {
            target_0209e85c(target_022557a4 + 0x168C);
        } while (M2C_FIELD(target_022557a4, u16 *, 0x168C) != 2);
        goto block_5;
    }
block_5:
    if (SendWmCommand2(target_0223c348) != 2) {
        return 0;
    }
    return 1;
}

/* Older version, not used by the build: the current source of this function is src/typed/usa/mw_calls_typed_ov030_usa_480_1_arm.c. */
void ov030_0223c580_usa_m2c_sweep_sp2p4_byte(void) {
    void *temp_r0;

    temp_r0 = target_022438b4(0x6F8, 0x20);
    target_022557a8 = temp_r0;
    target_020a6238(((void *)temp_r0) + 0x4F8, 0xA001);
    target_02214570(target_022557a8);
}

/* Older version, not used by the build: the current source of this function is src/typed/usa/mw_calls_typed_ov030_usa_480_1_arm.c. */
void ov030_0223c7dc_usa_m2c_sweep_sp2p4_natural(M2C_UNK arg0) {
    target_0223d040(arg0, target_022557a8 + 0x4C0);
}

/* Older version, not used by the build: the current source of this function is src/typed/usa/mw_calls_typed_ov030_usa_480_1_arm.c. */
void ov030_0223c7f8_usa_m2c_sweep_sp2p4_natural(M2C_UNK arg0) {
    target_0223d040(arg0, target_022557a8 + 0x4F0);
}

/* Older version, not used by the build: the current source of this function is src/typed/usa/mw_calls_typed_ov030_usa_480_1_arm.c. */
void ov030_0223c814_usa_m2c_sweep_sp2p4_natural(M2C_UNK arg0) {
    target_0223d040(arg0, target_022557a8 + 0x4C4);
}

/* Older version, not used by the build: the current source of this function is src/typed/usa/mw_calls_typed_ov030_usa_480_1_arm.c. */
void ov030_0223c834_usa_m2c_sweep_sp2p4_natural(M2C_UNK arg0) {
    target_0223d040(arg0, target_022557a8 + 0x4C8);
}

/* Older version, not used by the build: the current source of this function is src/typed/usa/mw_calls_typed_ov030_usa_480_1_arm.c. */
void ov030_0223c854_usa_m2c_sweep_sp2p4_natural(M2C_UNK arg0) {
    target_0223d040(arg0, target_022557a8 + 0x4CC);
}

void ov030_0223c874_usa_m2c_sweep_sp2p4_natural(s32 arg0) {
    MemCopyAsm(target_022557a8 + 0x440, arg0, 0x20);
}

