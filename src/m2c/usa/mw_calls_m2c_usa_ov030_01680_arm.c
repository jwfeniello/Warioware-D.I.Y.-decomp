/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MemFill32_0209561c target_0209561c
#define Strlen_020a6724 target_020a6724
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 MemFill32_0209561c();
 Strlen_020a6724();
 target_020a674c();
 target_022459f8();
 target_02248d80();
 target_0224a5c8();
 target_0224a61c();
extern M2C_UNK target_02256694;
void target_022493e0();

void ov030_0224728c_usa_m2c(M2C_UNK arg0, M2C_UNK arg1) {
    MemFill32_0209561c(arg0, 0, arg1);
}

void ov030_0224720c_usa_m2c(void) {
    target_020a674c();
}

void ov030_02247280_usa_m2c(void) {
    Strlen_020a6724();
}

void ov030_022493e0_usa_m2c(void) {
    target_02248d80();
    target_0224a5c8();
    target_0224a61c();
    M2C_FIELD(&target_02256694, M2C_UNK (**)(s32), 0x20)(M2C_FIELD(&target_02256694, s32 *, 8));
    M2C_FIELD(&target_02256694, M2C_UNK (**)(s32), 0x20)(M2C_FIELD(&target_02256694, s32 *, 0x10));
    M2C_FIELD(&target_02256694, M2C_UNK (**)(), 0)();
}

void ov030_02249424_usa_m2c(s32 arg0) {
    M2C_FIELD(&target_02256694, s32 *, 0x14) = 0;
    M2C_FIELD(&target_02256694, s32 *, 0) = arg0;
    target_022459f8(target_022493e0);
}

