/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleCalendarButtonAnimation ov003_021df18c_usa_arithmetic
#define SetEntryAnimation target_02011960
#define PlaySoundEffect target_02005ba4
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define DrawCalendarMessages target_021df3c0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

M2C_UNK PlaySoundEffect();
M2C_UNK MoveWidgetToAbsolutePositionAlt();
M2C_UNK SetEntryAnimation();
extern s32 target_021a2cbc;
void DrawCalendarMessages();

void HandleCalendarButtonAnimation(void *arg0, void *arg1) {
    s32 temp_r1;
    s32 temp_r8;
    s32 var_r9;
    u8 temp_r3;

    temp_r3 = M2C_FIELD(arg1, u8 *, 0xBC);
    if (target_021a2cbc == temp_r3) {
        return;
    }
    target_021a2cbc = (s32) temp_r3;
    PlaySoundEffect(arg0 + 0x120, 0xE);
    MoveWidgetToAbsolutePositionAlt(arg0 + 0x2E50, M2C_FIELD(arg1, s16 *, 0x14), M2C_FIELD(arg1, s16 *, 0x16), 8, 4);
    SetEntryAnimation(arg0 + 0x2E50, target_021a2cbc, 0);
    var_r9 = 0;
    do {
        temp_r1 = var_r9 + 3;
        if (var_r9 == target_021a2cbc) {
            SetEntryAnimation((void *) ((temp_r1 * 0x170) + (arg0 + 0x25B0)), 0, 1);
        } else {
            SetEntryAnimation((void *) ((temp_r1 * 0x170) + (arg0 + 0x25B0)), 0, 0);
        }
        var_r9 += 1;
    } while (var_r9 < 3);
    DrawCalendarMessages(arg0);
}

