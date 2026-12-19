/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_CMNlLoadResource target_02229e60
#define LoadBgScreenDataB target_02091b44
#define DWCi_FNTlDeleteBgLcd target_0224312c
#define DWCi_FNTlDrawRect target_022432e8
#define LoadSubBg0ScreenData target_02091ae4
#define LoadBgCharDataC target_02091d84
#define str_char_jtNull_nsc_l target_02250ac4
#define str_char_jbBgHl_ncg_l target_02250cf8
#define DWCi_CMNlFontFlag target_0222a058
#define DWCi_FNTlFormBgEx target_02242ec8
#define DWCi_MSGlGetEx target_0222e034
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 LoadBgScreenDataB();
 DWCi_CMNlLoadResource();
 DWCi_FNTlDeleteBgLcd();
 DWCi_FNTlDrawRect();
 target_02243454();
 target_022438d8();
M2C_UNK LoadSubBg0ScreenData();
M2C_UNK LoadBgCharDataC();
M2C_UNK str_char_jtNull_nsc_l();
M2C_UNK str_char_jbBgHl_ncg_l();
extern M2C_UNK target_02250ca8;
extern s32 target_022556f8;
extern u8 target_0225566c;
extern void *target_022556b4;
s32 DWCi_CMNlFontFlag();
s32 target_0222dec0();
s32 DWCi_FNTlFormBgEx();
u16 * DWCi_MSGlGetEx();
void * target_022438b4();

s32 ov030_02229dc8_usa_m2c(void) {
    if (target_0225566c == 0) {
        return 0;
    }
    DWCi_FNTlDeleteBgLcd(1);
    target_0225566c = 0;
    return 1;
}

void ov030_0222a30c_usa_m2c(void) {
    target_022438d8(&target_022556b4);
}

void ov030_0222a294_usa_m2c(void) {
    s32 temp_r0;

    target_022556b4 = target_022438b4(0xC0, 4);
    DWCi_CMNlLoadResource(str_char_jbBgHl_ncg_l, LoadBgCharDataC);
    temp_r0 = target_0222dec0();
    switch (temp_r0) {
    case 0:
        DWCi_CMNlLoadResource(M2C_FIELD(&target_02250ca8, M2C_UNK (**)(void *, M2C_UNK, s32), 0), LoadBgScreenDataB);
        return;
    case 1:
        DWCi_CMNlLoadResource(M2C_FIELD(&target_02250ca8, M2C_UNK (**)(void *, M2C_UNK, s32), 4), LoadBgScreenDataB);
        return;
    }
}

s32 ov030_02229cf4_usa_m2c(M2C_UNK arg0, M2C_UNK arg1, M2C_UNK arg2) {
    s32 temp_r4;
    u16 *temp_r5;

    if (target_0225566c != 0) {
        return 0;
    }
    DWCi_CMNlLoadResource(str_char_jtNull_nsc_l, LoadSubBg0ScreenData);
    *(s32 *)0x04001010 = 0x01920000;
    temp_r4 = DWCi_FNTlFormBgEx(1, 0);
    temp_r5 = DWCi_MSGlGetEx(target_022556f8, arg0, arg1, arg2);
    DWCi_FNTlDrawRect(temp_r4, 0x14U, 0U, 0xD8U, 0x40, 2, DWCi_CMNlFontFlag(), temp_r5);
    target_02243454(temp_r4);
    target_0225566c = 1;
    return 1;
}

