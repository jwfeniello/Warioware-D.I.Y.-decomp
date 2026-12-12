/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EditorFramePreviewButtonHandler_021f9d54 ov017_021f9d54_usa_coord_pairs
#define PlaySoundEffect target_02005ba4
#define MoveSpriteToObjectPos target_0200f144
#define RefreshObjectAnimationPreviews target_021fe09c
#define ArrangeEditorFramePreviews target_021fe9f0
#define SetAnimationCallback target_0200ee5c_a2268080218
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_02205524;
extern s32 target_021a2ba4;
void PlaySoundEffect(void *, s32);
void MoveSpriteToObjectPos(void *, void *, u16, s32);
void RefreshObjectAnimationPreviews(void *);
void ArrangeEditorFramePreviews(void *);

void EditorFramePreviewButtonHandler_021f9d54(void *arg0, void *arg1) {
    extern void SetAnimationCallback(void *, s32, Copy2);
    Copy2 local_0_2;

    u8 temp_r3;

    temp_r3 = M2C_FIELD(arg1, u8 *, 0xBC);
    if (target_021a2ba4 != temp_r3) {
        target_021a2ba4 = (s32) temp_r3;
        RefreshObjectAnimationPreviews(arg0);
        ArrangeEditorFramePreviews(arg0);
        MoveSpriteToObjectPos(arg0 + 0x7DD0, arg1, 8U, 4);
        local_0_2 = M2C_FIELD(&target_02205524, const Copy2 *, 0x220);
        local_0_2.word[1] = local_0_2.word[1] - 0x70;
        SetAnimationCallback(arg0 + 0x9B10, 0, local_0_2);
        PlaySoundEffect(arg0 + 0x2668, 0xE);
    }
}
