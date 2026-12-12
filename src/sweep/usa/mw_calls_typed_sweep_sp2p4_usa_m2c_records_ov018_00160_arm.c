/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TogglePlayButton ov018_021ef384_usa_m2c_records_sweep_sp2p4_natural
#define PlaySoundEffect target_02005ba4
#define SetSpriteAnimationIndex target_0200aa2c
#define ActivateButtonAndPlaySound target_02037bd4
#define AnimatePromptTextFromTable target_02037cf8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

struct Data_SetSpriteAnimationIndex_arg0 {
    u8 padding_0[120];
    s16 field_78;
};
struct Data_AnimatePromptTextFromTable_arg1 {
    u8 padding_0[4];
    u32 field_4;
};
struct Data_func_ov018_021ef384_arg0 {
    u8 padding_0[116178];
    u8 field_1c5d2;
};
void PlaySoundEffect(void *, s32);
void SetSpriteAnimationIndex(struct Data_SetSpriteAnimationIndex_arg0 *, s16);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);
void AnimatePromptTextFromTable(void *, struct Data_AnimatePromptTextFromTable_arg1 *, s32, s32);

void TogglePlayButton(struct Data_func_ov018_021ef384_arg0 *arg0, void *arg1) {
    s32 outgoing_0;
    s32 var_r2;

    if (arg0->field_1c5d2 != 0) {
        arg0->field_1c5d2 = 0;
        outgoing_0 = 0;
        ActivateButtonAndPlaySound(arg0, arg1, 0U, 1, outgoing_0);
        SetSpriteAnimationIndex((struct Data_SetSpriteAnimationIndex_arg0 *) (&arg0->padding_0[0x1BC] + 0xDC00), 0xAE);
        M2C_FIELD(arg0, s16 *, 0xDD0A) = 0x6E;
        PlaySoundEffect(&arg0->padding_0[0x5A0] + 0x2000, 0x4B);
    } else {
        arg0->field_1c5d2 = 1;
        outgoing_0 = 2;
        ActivateButtonAndPlaySound(arg0, arg1, 1U, 1, outgoing_0);
        SetSpriteAnimationIndex((struct Data_SetSpriteAnimationIndex_arg0 *) (&arg0->padding_0[0x1BC] + 0xDC00), 0xB0);
        M2C_FIELD(arg0, s16 *, 0xDD0A) = (s16) ((M2C_FIELD(arg0, s32 *, 0x209EC) * 0x14) + 0x46);
        PlaySoundEffect(&arg0->padding_0[0x5A0] + 0x2000, 0x4A);
    }
    if (arg0->field_1c5d2 == 0) {
        var_r2 = 1;
    } else {
        var_r2 = 0;
    }
    AnimatePromptTextFromTable(arg0, (struct Data_AnimatePromptTextFromTable_arg1 *) arg1, var_r2, 0);
}

