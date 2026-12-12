/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartFadeAndSetCursor_021e2a44 ov002_021e2a44_usa_point_update
#define gNoCallback target_020bfc00
#define SetMenuControlsVisibility target_020463c0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK gNoCallback;
extern M2C_UNK target_021ef7c0;
void SetMenuControlsVisibility();

void StartFadeAndSetCursor_021e2a44(void *arg0, void *arg1) {
    M2C_UNK outgoing_4;
    M2C_UNK outgoing_0;
    s32 temp_r1;

    M2C_FIELD(arg1, Copy2 *, 0xb4) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
    SetMenuControlsVisibility(arg0 + 0x21C9C, 2, 0x10, -1);
    {
        struct Point { s32 x, y; } point;
        point.x = M2C_FIELD(&target_021ef7c0, s32 *, 0x3A0);
        point.y = M2C_FIELD(&target_021ef7c0, s32 *, 0x3A4) - 0x70;
        *(struct Point *)&(M2C_FIELD(arg0, s32 *, 0x21D50)) = point;
    }
}
