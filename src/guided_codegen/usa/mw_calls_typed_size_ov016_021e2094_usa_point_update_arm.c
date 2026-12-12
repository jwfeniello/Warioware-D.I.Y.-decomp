/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestartAndShowControlAnimation ov016_021e2094_usa_point_update
#define SetControlVisibility target_0200ea20
#define gNoCallback target_020bfc00
#define RestartControlAnimation target_0200f274
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK gNoCallback;
extern M2C_UNK target_021e53f0;
void SetControlVisibility();
void RestartControlAnimation();

void RestartAndShowControlAnimation(void *arg0, void *arg1) {
    M2C_UNK outgoing_4;
    M2C_UNK outgoing_0;
    s32 temp_r1;

    M2C_FIELD(arg1, Copy2 *, 0x5c) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
    M2C_FIELD(arg1, Copy2 *, 0xb4) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
    SetControlVisibility(arg0 + 0x6700, 0);
    SetControlVisibility(arg0 + 0x6870, 0);
    SetControlVisibility(arg0 + 0x7280, 0);
    M2C_FIELD(arg0, s32 *, 0x8E6C) = 1;
    RestartControlAnimation(arg0 + 0x8D78, 0x1EU);
    {
        struct Point { s32 x, y; } point;
        point.x = M2C_FIELD(&target_021e53f0, s32 *, 0x118);
        point.y = M2C_FIELD(&target_021e53f0, s32 *, 0x11C) - 0x70;
        *(struct Point *)&(M2C_FIELD(arg0, s32 *, 0x8E2C)) = point;
    }
}
