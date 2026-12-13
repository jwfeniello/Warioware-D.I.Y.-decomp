/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetControlVisibility target_0200ea20
#define gNoCallback target_020bfc00
#define SetSpriteAnimationIndex target_0200aa2c
#define IsTransferEntryIdMismatched target_021fb094
#define IsTransferIdleFlagClear target_0220286c
#define PlaySoundEffect target_02005ba4
#define UpdateSpriteImageMatrix target_0200a90c
#define ConfigureTransferSceneLayers target_021fa5b0
#define StartTransferPromptAnimation target_02202800
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern M2C_UNK gNoCallback;
extern M2C_UNK target_02205fa0;
extern u8 target_02203c80[];
s32 IsTransferEntryIdMismatched(void *);
s32 IsTransferIdleFlagClear(void *);
void PlaySoundEffect(void *, s32);
void UpdateSpriteImageMatrix(void *);
void SetSpriteAnimationIndex(void *, s16);
void SetControlVisibility(void *, s32);
void ConfigureTransferSceneLayers(void *, s32);
void StartTransferPromptAnimation(void *, s32, s32);

void ov005_021fb0bc_usa_boundedarrays_v0(void *arg0) {
    struct ObjectArray_arg0_27dc_170_7 { u8 before[10204]; u8 items[7][368]; };
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 sp4;
    s32 sp0;
    s16 temp_r0_4;
    s16 temp_r1_2;
    s16 var_r5_2;
    s16 var_r6;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 var_r0;
    s32 var_r2;
    s32 var_r5;
    s32 var_r8;
    s32 var_r9;
    s8 var_r3;
    u8 temp_r1;
    void *temp_r4;
    void *temp_r4_2;
    void *temp_r7;

    temp_r7 = target_02203c80 + (M2C_FIELD(arg0, s32 *, 0x25FC) * 0x10);
    if (IsTransferIdleFlagClear(arg0) == 0) {
        var_r9 = 1;
    } else {
        var_r9 = 0;
    }
    if (IsTransferEntryIdMismatched(arg0) != 0) {
        temp_r0 = M2C_FIELD(&target_02205fa0, s32 *, 0x34C) - 0x70;
        sp10 = M2C_FIELD(&target_02205fa0, s32 *, 0x348);
        sp14 = temp_r0;
        sp0 = M2C_FIELD(&target_02205fa0, s32 *, 0x348);
        sp4 = temp_r0;
    } else {
        temp_r0_2 = M2C_FIELD(&target_02205fa0, s32 *, 0x32C) - 0x70;
        sp8 = M2C_FIELD(&target_02205fa0, s32 *, 0x328);
        spC = temp_r0_2;
        sp0 = M2C_FIELD(&target_02205fa0, s32 *, 0x328);
        sp4 = temp_r0_2;
    }
    M2C_FIELD(arg0, s32 *, 0x284DC) = sp0;
    M2C_FIELD(arg0, s32 *, 0x284E0) = sp4;
    if (var_r9 != 0) {
        ConfigureTransferSceneLayers(arg0, (s32) M2C_FIELD(temp_r7, u8 *, 2));
        SetControlVisibility(arg0 + 0x22BDC, 0);
        var_r8 = 0;
        do {
            temp_r0_3 = (s32)(((struct ObjectArray_arg0_27dc_170_7 *)arg0)->items[var_r8]);
            if (((u32) (M2C_FIELD(temp_r0_3, u8 *, 0x20) << 0x1C) >> 0x1F) != 0) {
                var_r3 = 1;
            } else {
                var_r3 = 0;
            }
            M2C_FIELD((arg0 + var_r8), s8 *, 0x2622) = var_r3;
            SetControlVisibility((void *) temp_r0_3, 0);
            var_r8 += 1;
        } while (var_r8 < 7);
        SetControlVisibility(arg0 + 0x27DC, 1);
    }
    temp_r4 = arg0 + 0x2F0C;
    var_r6 = M2C_FIELD(temp_r7, s16 *, 4);
    if ((M2C_FIELD(arg0, u8 *, 0x261D) != 0) && (M2C_FIELD(arg0, u8 *, 0x261E) != 0)) {
        var_r5 = 1;
    } else {
        var_r5 = 0;
    }
    temp_r0_4 = M2C_FIELD(temp_r7, s16 *, 6);
    if ((var_r6 == temp_r0_4) || ((s32) temp_r0_4 < 0)) {
        var_r5 = 0;
    }
    if ((var_r5 != 0) && ((s32) temp_r0_4 >= 0)) {
        var_r6 = temp_r0_4;
    }
    SetControlVisibility(temp_r4, 1);
    SetSpriteAnimationIndex(temp_r4 + 0xC8, var_r6);
    M2C_FIELD(temp_r4, s16 *, 0x14) = -0x32;
    M2C_FIELD(temp_r4, s16 *, 0x16) = (s16) M2C_FIELD(temp_r7, s16 *, 8);
    if ((M2C_FIELD(arg0, u8 *, 0x261D) != 0) && (var_r5 == 0)) {
        var_r2 = 1;
    } else {
        var_r2 = 0;
    }
    if (M2C_FIELD(temp_r7, u8 *, 1) != 0) {
        if (var_r2 == 0) {
            var_r2 = 1;
        } else {
            var_r2 = 0;
        }
    }
    M2C_FIELD(temp_r4, u8 *, 0xDF) = (u8) ((M2C_FIELD(temp_r4, u8 *, 0xDF) & ~1) | (var_r2 & 1));
    var_r0 = 0x1000;
    if (var_r2 != 0) {
        var_r0 = -0x1000;
    }
    M2C_FIELD(temp_r4, s32 *, 0xD4) = var_r0;
    M2C_FIELD(temp_r4, s32 *, 0xD8) = 0x1000;
    UpdateSpriteImageMatrix(temp_r4 + 0xC8);
    M2C_FIELD(arg0, s32 *, 0x260C) = -0x1E000;
    temp_r1 = M2C_FIELD(arg0, u8 *, 0x261D);
    if ((temp_r1 == 0) && ((s32) M2C_FIELD(temp_r7, s16 *, 0xA) >= 0)) {
        temp_r4_2 = arg0 + 0x307C;
        var_r5_2 = 0x128;
        if (M2C_FIELD(temp_r7, u8 *, 0) != 0) {
            var_r5_2 = -0x29;
        }
        SetControlVisibility(temp_r4_2, 1);
        SetSpriteAnimationIndex(temp_r4_2 + 0xC8, M2C_FIELD(temp_r7, s16 *, 0xA));
        M2C_FIELD(temp_r4_2, s16 *, 0x14) = var_r5_2;
    } else if ((temp_r1 != 0) && ((s32) M2C_FIELD(temp_r7, s16 *, 0xA) >= 0)) {
        SetControlVisibility(arg0 + 0x307C, 1);
    }
    if (var_r9 != 0) {
        StartTransferPromptAnimation(arg0, M2C_FIELD(&gNoCallback, s32 *, 0), M2C_FIELD(&gNoCallback, s32 *, 4));
    }
    temp_r1_2 = M2C_FIELD(temp_r7, s16 *, 0xE);
    if ((s32) temp_r1_2 >= 0) {
        PlaySoundEffect(arg0 + 0x4BB88, (s32) temp_r1_2);
    }
}

