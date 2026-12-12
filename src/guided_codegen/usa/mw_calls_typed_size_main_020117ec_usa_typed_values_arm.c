/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSpriteAnimationNode main_020117ec_usa_typed_values
#define SetSpriteAnimationIndex target_0200aa2c
#define UpdateSpriteIfActive target_02009ecc
#define AdvanceAnimationIfActive target_0200e344
#define GetArrayElement16 target_02088374
#define UpdateNodeIfChanged target_02089b1c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern s32 UpdateSpriteIfActive();
extern s32 SetSpriteAnimationIndex();
extern s32 AdvanceAnimationIfActive();
extern s32 GetArrayElement16();
extern s32 UpdateNodeIfChanged();

void UpdateSpriteAnimationNode(void *arg0, s32 arg1) {
    s16 temp_r5;
    s32 var_r2;
    u16 *temp_r0;
    u16 temp_r1;
    u16 temp_r5_2;
    u32 var_r3;

    UpdateSpriteIfActive(arg0 + 0xC8);
    if (M2C_FIELD(arg0, s32 *, 0x48) == 0) {
        return;
    }
    temp_r5 = M2C_FIELD(arg0, s16 *, 0x34);
    AdvanceAnimationIfActive(arg0, arg1);
    if ((M2C_FIELD(arg0, s16 *, 0x34) != temp_r5) && (M2C_FIELD(arg0, s16 *, 0x36) != -1)) {
        M2C_FIELD(arg0, s32 *, 0x100) = 0;
        M2C_FIELD(arg0, s32 *, 0xF0) = 0;
        if (((u32) (M2C_FIELD(arg0, u8 *, 0x40) << 0x1D) >> 0x1F) == 0) {
            SetSpriteAnimationIndex(arg0 + 0xC8, M2C_FIELD(arg0, s16 *, 0x36));
            return;
        }
        M2C_FIELD(arg0, s32 *, 0x100) = 3;
        SetSpriteAnimationIndex(arg0 + 0xC8, M2C_FIELD(arg0, s16 *, 0x36));
        temp_r0 = (u16 *) GetArrayElement16(M2C_FIELD(arg0, void **, 0xE4), (u32) (u16) M2C_FIELD(arg0, s16 *, 0x36));
        var_r2 = 0;
        var_r3 = 0;
        temp_r5_2 = M2C_FIELD(temp_r0, u16 *, 0);
        while (var_r3 < (u32) temp_r5_2) {
            temp_r1 = M2C_FIELD((M2C_FIELD(temp_r0, s32 *, 0xC) + (var_r3 * 8)), u16 *, 4);
            var_r3 += 1;
            var_r2 += temp_r1;
        }
        UpdateNodeIfChanged(arg0 + 0xE8, var_r2 << 0xC);
    }
}
