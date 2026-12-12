/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallSetTransferSlotEnabledC ov005_021f81d8_usa_m2c
#define CallUpdateTransferRecordScrollAnimation ov005_021f72a4_usa_m2c
#define SetModeAndExitScene ov005_021f6708_usa_m2c
#define DrawTextWithRect ov005_021f7e90_usa_m2c
#define NNSi_G2dFontGetTextRect target_0208a224
#define UpdateTransferRecordScrollAnimation target_021f7120
#define EnableTransferSlot9 target_021f81e4
#define OpenTransferredItemScene target_02202d18
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 NNSi_G2dFontGetTextRect();
 UpdateTransferRecordScrollAnimation();
 EnableTransferSlot9();
 OpenTransferredItemScene();
extern s32 target_020c0b78;

void CallSetTransferSlotEnabledC(void) {
    EnableTransferSlot9();
}

void CallUpdateTransferRecordScrollAnimation(void) {
    UpdateTransferRecordScrollAnimation();
}

void SetModeAndExitScene(M2C_UNK arg0) {
    target_020c0b78 = 1;
    OpenTransferredItemScene(arg0, 0);
}

void DrawTextWithRect(s32 *arg0, void *arg1, s32 arg2) {
    NNSi_G2dFontGetTextRect(arg0, M2C_FIELD(arg1, s32 *, 4), M2C_FIELD(arg1, s32 *, 8), M2C_FIELD(arg1, s32 *, 0xC), arg2);
}

