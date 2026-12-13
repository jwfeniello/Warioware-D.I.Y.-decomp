/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTransferPromptSpriteAnimation ov005_021ed19c_usa_reverse_pairs
#define SetSpriteAnimationIndex target_0200aa2c
#define SetTransferPromptCallback target_021fc004_a2268080218
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_02204fa0;
extern s32 target_021a2bd8;
void SetSpriteAnimationIndex(void *, s16);

void UpdateTransferPromptSpriteAnimation(void *arg0) {
    extern void SetTransferPromptCallback(void *, s32, Copy2);
    Copy2 local_0_2;

    s16 var_r1;
    s32 var_r7;

    var_r7 = 0;
    do {
        if (target_021a2bd8 == 0) {
            var_r1 = 0x8A;
        } else {
            var_r1 = 0x8D;
        }
        SetSpriteAnimationIndex(((var_r7 + 0xE) * 0x170) + (s32) (arg0 + 0x6E74) + 0xC8, var_r1);
        var_r7 += 1;
    } while (var_r7 < 6);
    M2C_FIELD(arg0, s32 *, 0x2534) = 0;
    local_0_2 = M2C_FIELD(&target_02204fa0, const Copy2 *, 0xA00);
    local_0_2.word[1] = local_0_2.word[1] - 0x70;
    SetTransferPromptCallback(arg0, 1, local_0_2);
    M2C_FIELD(arg0, u8 *, 0x264C) = (u8) (M2C_FIELD(arg0, u8 *, 0x264C) | 0x80);
}
