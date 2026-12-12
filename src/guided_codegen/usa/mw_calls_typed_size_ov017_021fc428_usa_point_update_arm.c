/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartFrameEditorAnimation ov017_021fc428_usa_point_update
#define SetAnimationCallback target_0200ee5c
#define ShowControlWithParams target_02012198
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_02205524;
void SetAnimationCallback();
void ShowControlWithParams();

void StartFrameEditorAnimation(void *arg0) {
    extern const Copy2 target_020bfc00_a902;
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    u8 outgoing_0;
    s32 temp_r1;

    SetAnimationCallback(arg0 + 0xA280, 0, target_020bfc00_a902);
    outgoing_0 = 1;
    ShowControlWithParams(arg0 + 0xF7D8, 2, 0x10, 1, outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = M2C_FIELD(&target_02205524, s32 *, 0x78);
        point.y = M2C_FIELD(&target_02205524, s32 *, 0x7C) - 0x70;
        *(struct Point *)&(M2C_FIELD(arg0, s32 *, 0xF88C)) = point;
    }
}
