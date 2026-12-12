/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectMessageEntry main_02044bc4_usa_m2c
#define SetPanelGuideModes main_02044d28_usa_m2c
#define CallLoadCanvasTextScreen main_02043688_usa_m2c
#define CanAdvanceEntryIndex main_02044aac_usa_m2c
#define FlushPendingStreamIfNeeded main_02044db0_usa_m2c
#define AnimatePanelGuideSpriteLeft target_02045294
#define AnimatePanelGuideSpriteRight target_020454a4
#define LoadCanvasTextScreen target_02043694
#define LoadMessageEntryText target_02044b0c
#define ComputeMessageScrollPosition target_02045c58
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 LoadCanvasTextScreen();
 LoadMessageEntryText();
 AnimatePanelGuideSpriteLeft();
 AnimatePanelGuideSpriteRight();
 ComputeMessageScrollPosition();
extern M2C_UNK gMessageBank;
s32 GetMessageString();

void SelectMessageEntry(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x13DC) = arg1;
    M2C_FIELD(arg0, s32 *, 0x13E0) = -1;
    LoadMessageEntryText(arg0, GetMessageString(&gMessageBank, M2C_FIELD(arg0, s32 *, 0x13DC)));
}

void SetPanelGuideModes(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg1 != 0) {
        if (arg2 != 0) {
            AnimatePanelGuideSpriteLeft(arg0, 2U);
        }
        if (arg3 == 0) {
            return;
        }
        AnimatePanelGuideSpriteRight(arg0, 2U);
        return;
    }
    if (arg2 != 0) {
        AnimatePanelGuideSpriteLeft(arg0, 3U);
    }
    if (arg3 == 0) {
        return;
    }
    AnimatePanelGuideSpriteRight(arg0, 3U);
}

void CallLoadCanvasTextScreen(void) {
    LoadCanvasTextScreen();
}

s32 CanAdvanceEntryIndex(void *arg0) {
    s32 var_ip;
    s32 var_lr;
    u32 temp_r4;

    var_ip = 1;
    var_lr = 0;
    temp_r4 = (u32) (M2C_FIELD(arg0, u8 *, 0x1400) << 0x1E) >> 0x1F;
    if ((temp_r4 != 0) && ((s32) M2C_FIELD(arg0, s8 *, 0x13F1) < (s32) M2C_FIELD(arg0, u8 *, 0x13F2))) {
        var_lr = 1;
    }
    if ((var_lr == 0) && ((temp_r4 != 0) || ((s32) M2C_FIELD(arg0, s8 *, 0x13F1) <= 0))) {
        var_ip = 0;
    }
    return var_ip;
}

void FlushPendingStreamIfNeeded(void *arg0) {
    if (((s32) M2C_FIELD(arg0, s16 *, 0x13FC) <= (s32) M2C_FIELD(arg0, s16 *, 0x13FA)) && ((s32) M2C_FIELD(arg0, s16 *, 0x13FE) <= 0)) {
        return;
    }
    M2C_FIELD(arg0, u8 *, 0x1400) = (u8) (M2C_FIELD(arg0, u8 *, 0x1400) | 8);
    M2C_FIELD(arg0, s8 *, 0x13F3) = 0;
    ComputeMessageScrollPosition(arg0);
    M2C_FIELD(arg0, s16 *, 0x13FE) = 0;
}

