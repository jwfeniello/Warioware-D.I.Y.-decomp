/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestartMenuControlAnimationA87 ov002_021e249c_usa_point_update
#define gNoCallback target_020bfc00
#define gSaveManagerHigh target_021cad24
#define SetControlVisibility target_0200ea20
#define RestartControlAnimation target_0200f274
#define SetEntryAnimation target_02011960
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK gNoCallback;
extern M2C_UNK target_021a4d24;
extern M2C_UNK gSaveManagerHigh;
extern M2C_UNK target_021ef7c0;
void SetControlVisibility();
void RestartControlAnimation();
void SetEntryAnimation();

void RestartMenuControlAnimationA87(void *arg0, void *arg1) {
    M2C_UNK outgoing_4;
    M2C_UNK outgoing_0;
    s32 temp_r1;

    M2C_FIELD(arg1, Copy2 *, 0xb4) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
    M2C_FIELD(&gSaveManagerHigh, s8 *, 0xB08) = 1;
    M2C_FIELD(&target_021a4d24, s8 *, 0xA87) = 1;
    SetEntryAnimation(arg0 + 0xB774, 1, 0);
    SetControlVisibility(arg0 + 0xDCD4, 1);
    M2C_FIELD(arg0, s8 *, 0x2DC59) = 1;
    RestartControlAnimation(arg0 + 0x21C9C, 0x1EU);
    {
        struct Point { s32 x, y; } point;
        point.x = M2C_FIELD(&target_021ef7c0, s32 *, 0x1B0);
        point.y = M2C_FIELD(&target_021ef7c0, s32 *, 0x1B4) - 0x70;
        *(struct Point *)&(M2C_FIELD(arg0, s32 *, 0x21D50)) = point;
    }
}
