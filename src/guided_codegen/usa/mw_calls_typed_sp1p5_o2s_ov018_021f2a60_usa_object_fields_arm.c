/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectSoundSlotPromptOption ov018_021f2a60_usa_object_fields
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define PlaySoundEffect target_02005ba4
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define AnimatePromptTextFromTable target_02037cf8
#define SetSoundSlotParameter target_021f4ca0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

void PlaySoundEffect(void *, s32);
void SetSpriteAnimationIndex(void *, s16);
void SetControlVisibility(void *, s32);
void MoveWidgetToAbsolutePositionAlt(void *, s16, s32, u16, u8);
void AnimatePromptTextFromTable(void *, void *, s32, s32);
void SetSoundSlotParameter(s32, u8, u8);

void SelectSoundSlotPromptOption(void *arg0, void *arg1) {
    s32 temp_r0;
    u8 temp_r6;

    temp_r6 = M2C_FIELD(arg1, u8 *, 0xBC);
    if (M2C_FIELD(arg0, s32 *, 0x209F8) != temp_r6) {
        AnimatePromptTextFromTable(arg0, arg1, 0, 0);
        M2C_FIELD(arg0, s32 *, 0x209F8) = (s32) temp_r6;
        MoveWidgetToAbsolutePositionAlt(arg0 + 0x1ABDC, M2C_FIELD(arg1, s16 *, 0x14), (s32) M2C_FIELD(arg1, s16 *, 0x16), 8U, 4U);
        SetSpriteAnimationIndex(arg0 + 0x1AE14, (s16) (M2C_FIELD(arg0, s32 *, 0x209F8) + 0x6A));
        temp_r0 = M2C_FIELD(arg0, s32 *, 0x209F8);
        if (temp_r0 != 0) {
            SetSpriteAnimationIndex(arg0 + 0x1AF84, (s16) (temp_r0 + 0x6E));
            SetControlVisibility(arg0 + 0x1AEBC, 1);
        } else {
            SetControlVisibility(arg0 + 0x1AEBC, 0);
        }
{u8 *base=(u8*)arg0 + 0x20000;u32 x=*(s32 *)(base+(2540));u32 y=*(s32 *)(base+(2552));SetSoundSlotParameter((s32)arg0,x,y);}
        PlaySoundEffect(arg0 + 0x25A0, 0xE);
    }
}
