/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartCanvasScrollXNegative ov017_021ea388_usa_recovered_operand
#define _s32_div_f target_020b3f68
#define ApplySpriteOnce target_02005bbc
#define ActivateButtonAndPlaySound target_02037bd4
#define ClampInt_021e4664 target_021e4664
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

s32 _s32_div_f(s32, s32);
void ApplySpriteOnce(void *, s32);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);
void ClampInt_021e4664(s32 *, s32, s32);

void StartCanvasScrollXNegative(void *arg0, void *arg1) {
    s32 temp_r2;
    s32 temp_r4;
    u32 temp_r0;

    if (((u32) (M2C_FIELD(arg1, u8 *, 0x21) << 0x19) >> 0x1F) == 0) {
        return;
    }
    M2C_FIELD(arg0, s32 *, 0x1DD74) = -1;
    M2C_FIELD(arg0, s8 *, 0x1CDA0) = 0;
    ActivateButtonAndPlaySound(arg0, arg1, 0U, 1, 0);
    ApplySpriteOnce(arg0 + 0x2B7C, 0xA7);
    temp_r4 = M2C_FIELD(arg0, s32 *, 0x1DD54);
    temp_r0 = (temp_r4 - M2C_FIELD(arg0, s32 *, 0x1DD5C)) + _s32_div_f(M2C_FIELD(arg0, s32 *, 0x1DDDC) << 0xC, M2C_FIELD(arg0, s32 *, 0x1DD98));
    temp_r2 = (s32)temp_r0 / 2;
    ClampInt_021e4664(arg0 + 0x1DD4C, temp_r2, temp_r4 - (temp_r2));
}
