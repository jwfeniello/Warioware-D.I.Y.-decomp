/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ghiEncryptorParseASN1Sequence main_020580f4_usa_m2c
#define gsifree target_0205122c
#define ghiEnumConnections target_02057d64
#define ghiCleanupConnections target_02057ef0
#define ghiNewPost target_0205a59c
#define ghiEncryptorReadNBOLength target_0205808c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 gsifree();
 target_02057560();
 target_02057564();
 target_02057568();
 ghiEnumConnections();
 ghiCleanupConnections();
 target_02059e60();
 ghiNewPost();
 target_0205a718();
extern s32 ghiEncryptorReadNBOLength();
extern s32 target_021ccd68;
extern s32 target_021ccd7c;
s32 target_02057418();

void main_0205a508_usa_m2c(void) {
    target_0205a718();
}

void main_0205a01c_usa_m2c(void) {
    s32 temp_r1;

    target_02057564();
    temp_r1 = target_021ccd7c - 1;
    target_021ccd7c = temp_r1;
    if (temp_r1 == 0) {
        ghiCleanupConnections();
        if (target_021ccd68 != 0) {
            gsifree();
            target_021ccd68 = 0;
        }
        target_02057568();
        target_02057560();
        return;
    }
    target_02057568();
}

s32 ghiEncryptorParseASN1Sequence(M2C_UNK *arg0, u32 *arg1) {
    u32 sp4;
    s8 sp0;
    s32 var_r0;

    sp0 = 0;
    if (target_02057418(arg0, &sp0, 1) == 0) {
        return 0;
    }
    if (sp0 != 0x30) {
        return 0;
    }
    if (target_02057418(arg0, &sp0, 1) == 0) {
        return 0;
    }
    if ((sp0 & 0x80) == 0x80) {
        sp0 ^= 0x80;
        sp4 = 0;
        if (ghiEncryptorReadNBOLength(arg0, &sp4, (u32) sp0) == 0) {
            return 0;
        }
        if ((s32) sp4 > (s32) (M2C_FIELD(arg0, s32 *, 0xC) - M2C_FIELD(arg0, s32 *, 0x10))) {
            var_r0 = 0;
        } else {
            *arg1 = sp4;
            var_r0 = 1;
        }
        return var_r0;
    }
    if ((s32) sp0 > (s32) (M2C_FIELD(arg0, s32 *, 0xC) - M2C_FIELD(arg0, s32 *, 0x10))) {
        return 0;
    }
    *arg1 = (u32) sp0;
    return 1;
}

void main_0205a454_usa_m2c(void) {
    ghiNewPost();
}

void main_0205a3c8_usa_m2c(void) {
    ghiEnumConnections(target_02059e60);
}

