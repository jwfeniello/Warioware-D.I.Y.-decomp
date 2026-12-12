/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartMenuCursorTransition ov002_021e3b28_usa_coordinate_fields
#define ActivateButtonAndPlaySound target_02037bd4
#define StartCursorTransition target_021e63c8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
M2C_UNK ActivateButtonAndPlaySound();
M2C_UNK StartCursorTransition();
extern M2C_UNK target_021ef7c0;
extern s32 target_021a2cc4;

void StartMenuCursorTransition(void *arg0, M2C_UNK arg1) {
    Copy2 local_4_2;

    if (((s32) target_021a2cc4 >= 0) && ((s32) target_021a2cc4 < 0x16)) {
        ActivateButtonAndPlaySound(arg0, arg1, 0, 1, 0);
        local_4_2 = M2C_FIELD(&target_021ef7c0, const Copy2 *, 0x2E8);
        local_4_2.word[1] -= 0x70;
        StartCursorTransition(arg0, local_4_2, 0);
    }
}
