/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PositionKeyboardKeyControl main_0203ff2c_usa_Function
#define SetControlVisibility target_0200ea20
#define GetMenuItemPositionY target_020402fc
#define GetKeyboardKeyXPosition target_02040340
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetControlPositionAndRefresh target_0200ef44
/* NAMES END */
typedef unsigned char u8;
typedef short s16;
typedef int s32;

#define F(p, t, o) (*(t *)((u8 *)(p) + (o)))

extern "C" {
void SetControlVisibility(u8 *p, s32 v);
s32 GetMenuItemPositionY(u8 *self, s32 rem, s32 quot);
s32 GetKeyboardKeyXPosition(u8 *self, s32 rem, s32 quot);
void MoveWidgetToAbsolutePositionAlt(u8 *p, s32 a, s32 b, s32 c, s32 d);
void SetControlPositionAndRefresh(u8 *p, s32 a, s32 b);
}

typedef struct { u8 lo : 3; u8 flag : 1; u8 hi : 4; } Bits8544;
extern "C" void PositionKeyboardKeyControl(u8 *self, s32 idx)
{
    if (idx == -1 || idx == F(self, s32, 0x9998) * 0x12) {
        SetControlVisibility(self + 0x8524, 0);
        SetControlVisibility(self + 0x9814, 0);
        return;
    }
    s32 q = idx / 0x12;
    s32 r = idx % 0x12;
    s32 a = GetMenuItemPositionY(self, r, q);
    s32 b = GetKeyboardKeyXPosition(self, r, q);
    if (((Bits8544 *)(self + 0x8544))->flag) {
        MoveWidgetToAbsolutePositionAlt(self + 0x8524, a, b, 8, 4);
    } else {
        SetControlPositionAndRefresh(self + 0x8524, a, b);
    }
    SetControlVisibility(self + 0x8524, 1);
    F(self, s16, 0x9828) = a;
    F(self, s16, 0x982a) = b;
    SetControlVisibility(self + 0x9814, self[0x99b4]);
}
