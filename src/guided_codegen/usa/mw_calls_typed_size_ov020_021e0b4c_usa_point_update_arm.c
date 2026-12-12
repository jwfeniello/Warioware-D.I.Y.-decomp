/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateAnimationAndReleaseHandle ov020_021e0b4c_usa_point_update
#define ShowControlWithParams target_02012198
#define UpdateAnimationTimer target_0200d814
#define ReleaseHandle_0208c230 target_0208c230_a2
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_021e77e0;
extern u32 target_021a2c38;
void UpdateAnimationTimer();
void ShowControlWithParams();

extern void ReleaseHandle_0208c230(void *, int);

void UpdateAnimationAndReleaseHandle(void *arg0, s32 arg1) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    u8 outgoing_0;
    s32 temp_r1;

    UpdateAnimationTimer(arg1 + 0x24);
    M2C_FIELD(arg0, Copy2 *, 0x2760) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    ReleaseHandle_0208c230(arg0 + 0x411C8, 30);
    if (target_021a2c38 == 1) {
        outgoing_0 = 1;
        ShowControlWithParams(arg0 + 0xD564, 2, 1, 1, outgoing_0);
    } else {
        outgoing_0 = 1;
        ShowControlWithParams(arg0 + 0xD564, 2, 0x10, 1, outgoing_0);
    }
    {
        struct Point { s32 x, y; } point;
        point.x = M2C_FIELD(&target_021e77e0, s32 *, 8);
        point.y = M2C_FIELD(&target_021e77e0, s32 *, 0xC) - 0x70;
        *(struct Point *)&(M2C_FIELD(arg0, s32 *, 0xD618)) = point;
    }
}
