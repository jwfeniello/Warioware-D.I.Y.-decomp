/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ZoomInGraphicsCanvas ov017_021e8598_usa_recovered_operand
#define GetBrushSizeIndex target_021f5e64
#define PlaySoundEffect target_02005ba4
#define StartAnimationSimple target_0200d730
#define UpdateAnimationTimer target_0200d814
#define AnimatePromptTextFromTable target_02037cf8
#define DynamicCast target_020b6384
#define SetSpriteAnimationIndex target_0200aa2c
#define ClampInt_021e4664 target_021e4664
#define DrawGraphicsEditorBrushPanel_021f33b0 target_021f33b0
#define SetZoomLevelIcon target_021f3518
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define NULL 0

struct Data_SetSpriteAnimationIndex_arg0 {
    u8 padding_0[28];
    u32 field_1c;
    u8 padding_20[12];
    u32 field_2c;
    u8 padding_30[72];
    s16 field_78;
};
struct Data_UpdateAnimationTimer_arg0 {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_AnimatePromptTextFromTable_arg1_field4 {
    u8 padding_0[16];
    u32 field_10;
};
struct Data_AnimatePromptTextFromTable_arg1 {
    u8 padding_0[4];
    struct Data_AnimatePromptTextFromTable_arg1_field4 * field_4;
};
struct Data_func_ov017_021e8598_arg0 {
    u8 padding_0[118181];
    u8 field_1cda5;
    u8 field_1cda6;
    u8 padding_1cda7[39];
    u8 field_1cdce;
    u8 padding_1cdcf[4021];
    s32 field_1dd84;
    u8 padding_1dd88[8];
    s32 field_1dd90;
    u32 field_1dd94;
    u32 field_1dd98;
    u32 field_1dd9c;
};
struct Data_func_ov017_021f33b0_arg0 {
    u8 padding_0[118172];
    u8 field_1cd9c;
    u8 padding_1cd9d[8];
    u8 field_1cda5;
};
struct Data_func_ov017_021f3518_arg0 {
    u8 padding_0[122244];
    s32 field_1dd84;
};
struct Data_func_ov017_021f5e64_arg0 {
    u8 padding_0[122244];
    s32 field_1dd84;
};

extern M2C_UNK target_021ff8e4;
extern s32 target_020c0544;
extern s32 target_020c0588;
s32 DynamicCast(u32 *, M2C_UNK *, M2C_UNK *, s32);
s32 GetBrushSizeIndex(struct Data_func_ov017_021f5e64_arg0 *);
void PlaySoundEffect(void *, s32);
void SetSpriteAnimationIndex(struct Data_SetSpriteAnimationIndex_arg0 *, s16);
void StartAnimationSimple(void *, s32, s32);
void UpdateAnimationTimer();
void AnimatePromptTextFromTable(void *, struct Data_AnimatePromptTextFromTable_arg1 *, s32, s32);
void ClampInt_021e4664(s32 *, s32, s32);
void DrawGraphicsEditorBrushPanel_021f33b0(struct Data_func_ov017_021f33b0_arg0 *);
void SetZoomLevelIcon(struct Data_func_ov017_021f3518_arg0 *);

void ZoomInGraphicsCanvas(struct Data_func_ov017_021e8598_arg0 *arg0, void *arg1) {
    s32 temp_r2;
    s32 temp_r2_2;
    struct Data_UpdateAnimationTimer_arg0 *temp_r0;
    void *var_r4;

    if (arg0->field_1dd84 == arg0->field_1dd94) {
        SetSpriteAnimationIndex((struct Data_SetSpriteAnimationIndex_arg0 *) (&arg0->padding_0[0x36C0] + 0x8000), 0xD1);
    }
    if ((s32) arg0->field_1dd84 >= (s32) arg0->field_1dd90) {
        AnimatePromptTextFromTable(arg0, (struct Data_AnimatePromptTextFromTable_arg1 *) arg1, 0, 0);
        PlaySoundEffect(&arg0->padding_0[0x364] + 0x2800, 3);
        return;
    }
    var_r4 = arg1;
    arg0->field_1cdce = 1;
    if (arg1 != NULL) {
        var_r4 = (void *) DynamicCast((u32 *) arg1, &target_020c0544, &target_020c0588, -1);
    }
    if (arg0->field_1dd98 == (arg0->field_1dd84 << 0xC)) {
        arg0->field_1cda6 = arg0->field_1cda5;
        arg0->field_1cda5 = 0;
        DrawGraphicsEditorBrushPanel_021f33b0((struct Data_func_ov017_021f33b0_arg0 *) arg0);
    }
    arg0->field_1dd98 = arg0->field_1dd84 << 0xC;
    temp_r2 = arg0->field_1dd84 << 0xC;
    arg0->field_1dd9c = (u32) ((s32) (temp_r2 + ((u32) (temp_r2 >> 2) >> 0x1D)) >> 3);
    temp_r2_2 = arg0->field_1dd84 * 2;
    arg0->field_1dd84 = temp_r2_2;
    temp_r0 = var_r4 + 0x24;
    if ((s32) arg0->field_1dd90 > (s32)arg0->field_1dd84) {
        UpdateAnimationTimer(temp_r0, ((unsigned char *)arg0 + 0x1d000));
        StartAnimationSimple(var_r4 + 0x24, 0, 0xCC);
    } else {
        UpdateAnimationTimer(temp_r0, ((unsigned char *)arg0 + 0x1d000));
        StartAnimationSimple(var_r4 + 0x24, 0, 0xCE);
    }
    ClampInt_021e4664((s32 *) (&arg0->padding_0[0x184] + 0x1DC00), (s32) arg0->field_1dd94, arg0->field_1dd90);
    SetZoomLevelIcon((struct Data_func_ov017_021f3518_arg0 *) arg0);
    AnimatePromptTextFromTable(arg0, (struct Data_AnimatePromptTextFromTable_arg1 *) arg1, GetBrushSizeIndex((struct Data_func_ov017_021f5e64_arg0 *) arg0), 0);
    PlaySoundEffect(&arg0->padding_0[0x364] + 0x2800, (s32) *(s16 *)((u8 *)&target_021ff8e4 + (GetBrushSizeIndex((struct Data_func_ov017_021f5e64_arg0 *) arg0) * 2)));
}
