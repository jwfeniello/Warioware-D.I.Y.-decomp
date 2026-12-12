/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AdjustSelectionAndPlaySound ov004_021e7734_usa_game_expression
#define MoveSpriteToObjectPos target_0200f144
#define SetSceneSettingValue_0B5A_2B7A target_021ea444
#define GetSceneSelectionIndex_021ea4b8 target_021ea4b8
#define GetSceneSelectionIndex_021ea560 target_021ea560
#define PlaySoundEffect target_02005ba4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

M2C_UNK MoveSpriteToObjectPos();
M2C_UNK SetSceneSettingValue_0B5A_2B7A();
extern u8 target_021a2b5d;
s32 GetSceneSelectionIndex_021ea4b8(void *, u8);
s32 GetSceneSelectionIndex_021ea560();
u32 PlaySoundEffect();

void AdjustSelectionAndPlaySound(void *arg0, void *arg1) {
    s16 temp_r5_2;
    u8 temp_r5;
    u8 temp_r6;

    temp_r6 = target_021a2b5d;
    temp_r5 = M2C_FIELD(arg1, u8 *, 0xBC);
    { s32 result = GetSceneSelectionIndex_021ea4b8(arg0, temp_r6); temp_r5_2 = result + temp_r5; }
    if (temp_r5_2 == GetSceneSelectionIndex_021ea560(arg0, temp_r6)) {
        return;
    }
    PlaySoundEffect(arg0 + 0x120, 0xE);
    SetSceneSettingValue_0B5A_2B7A(arg0, temp_r6, temp_r5_2);
    MoveSpriteToObjectPos(arg0 + 0x198E0, arg1, 8, 4);
}

