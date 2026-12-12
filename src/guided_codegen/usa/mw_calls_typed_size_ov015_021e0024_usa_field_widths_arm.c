/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleRuleFrameSizeButton ov015_021e0024_usa_field_widths
#define GetRuleFrameSizeCategory target_021e19c0
#define PlaySoundEffect target_02005ba4
#define SetSpriteAnimationIndex target_0200aa2c
#define SetAnimationCallback target_0200ee5c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define DrawRuleBackgroundPreview target_021e1088
#define UpdateRuleFrameControlVisibility target_021e1954
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_021e3040;
extern s32 target_020c0b68;
u32 GetRuleFrameSizeCategory();
void PlaySoundEffect();
void SetSpriteAnimationIndex();
void SetAnimationCallback();
void MoveWidgetToAbsolutePositionAlt();
void DrawRuleBackgroundPreview();
void UpdateRuleFrameControlVisibility();

void HandleRuleFrameSizeButton(void *arg0, void *arg1) {
    Copy2 local_4_2;
    u8 outgoing_0;

    s32 temp_r1;

    temp_r1 = M2C_FIELD(arg1, u8 *, 0xBC) - 1;
    if (target_020c0b68 != temp_r1) {
        target_020c0b68 = temp_r1;
        SetSpriteAnimationIndex(arg0 + 0x156C4, (s16) (GetRuleFrameSizeCategory(arg0, temp_r1) + 0x45));
        outgoing_0 = 4;
        MoveWidgetToAbsolutePositionAlt(arg0 + 0x155FC, M2C_FIELD(arg1, s16 *, 0x14), (s32) M2C_FIELD(arg1, s16 *, 0x16), 8U, outgoing_0);
        DrawRuleBackgroundPreview(arg0);
        local_4_2=M2C_FIELD(&target_021e3040,const Copy2 *,0x78);
        local_4_2.word[1]-=0x70;
        SetAnimationCallback(arg0 + 0x13A6C, 0, local_4_2);
        UpdateRuleFrameControlVisibility(arg0);
        PlaySoundEffect(arg0 + 0x125AC, 0xE);
    }
}
