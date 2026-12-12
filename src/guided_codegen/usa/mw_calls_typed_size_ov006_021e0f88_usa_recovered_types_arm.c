/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowProfileSettingsEntry ov006_021e0f88_usa_recovered_types
#define SetSoundModeBySetting target_020060b8
#define SetControlVisibility target_0200ea20
#define MoveSpriteToObjectPos target_0200f144
#define SetEntryAnimation target_02011960
#define SetMenuMessageTextExpanded target_02043ae4
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

M2C_UNK SetSoundModeBySetting();
M2C_UNK SetControlVisibility();
M2C_UNK MoveSpriteToObjectPos();
M2C_UNK SetEntryAnimation();
M2C_UNK SetMenuMessageTextExpanded();
extern M2C_UNK target_020ca010;
extern M2C_UNK gMessageBank;
s32 GetMessageString();

void ShowProfileSettingsEntry(void *arg0, s32 arg1) {
    s32 temp_r0;
    s32 var_r1;
    s32 var_r2;
    s32 var_r8;

    var_r8 = 0;
    do {
        temp_r0 = (var_r8 * 0x170) + (arg0 + 0x3A60);
        if (arg1 == var_r8) {
            var_r1 = 1;
        } else {
            var_r1 = 0;
        }
        M2C_FIELD(temp_r0, u8 *, 0x20) = ((M2C_FIELD(temp_r0, u8 *, 0x20) & ~0x80) | (((u32)var_r1 << 31) >> 24));
        if (arg1 == var_r8) {
            var_r2 = 1;
        } else {
            var_r2 = 0;
        }
        SetEntryAnimation(temp_r0, 0, var_r2);
        var_r8 += 1;
    } while (var_r8 <= 1);
    M2C_FIELD(arg0, s32 *, 0x11BE8) = arg1;
    SetSoundModeBySetting(&target_020ca010, arg1);
    SetMenuMessageTextExpanded(arg0 + 0x23E8, GetMessageString(&gMessageBank, M2C_FIELD(arg0, s32 *, 0x11BE8) + 0x180009));
    SetControlVisibility(arg0 + 0x3D40, 1);
    MoveSpriteToObjectPos(arg0 + 0x3D40, (M2C_FIELD(arg0, s32 *, 0x11BE8) * 0x170) + (s32) (arg0 + 0x3A60), 8, 4);
}
