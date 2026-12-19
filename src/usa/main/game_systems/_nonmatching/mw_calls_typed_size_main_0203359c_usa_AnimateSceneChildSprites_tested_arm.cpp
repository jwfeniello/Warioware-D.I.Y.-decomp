/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimateSceneChildSprites main_0203359c_usa_AnimateSceneChildSprites
#define PushMotionKeyframe target_0200d78c
#define gTypeInfoCDisplayObject target_020c0544
#define gRandom target_01ffe200
#define StopMicrogameDisplayEffects target_0203378c
#define SetControlVisibility target_0200ea20
#define UpdateSpriteIfActive target_02009ecc
#define ClearMotion target_0200d814
#define CountMicrogameObjectOams target_020345d4
#define NextMicrogameRandomValue target_01ff8024
#define GetDisplayChild target_0201168c
#define DynamicCast target_020b6384
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
extern "C" {
extern u8 gTypeInfoCDisplayObject[], target_020c0588[], gRandom[];
void StopMicrogameDisplayEffects(u8 *), SetControlVisibility(u8 *, int),
    UpdateSpriteIfActive(u8 *, int), ClearMotion(u8 *),
    PushMotionKeyframe(u8 *, int, int, int, int, int, int);
int CountMicrogameObjectOams(u8 *);
unsigned NextMicrogameRandomValue(u8 *);
u8 *GetDisplayChild(u8 *, int), *DynamicCast(u8 *, void *, void *, int);
}

extern "C" void AnimateSceneChildSprites(u8 *scene) {
    u16 time;
    StopMicrogameDisplayEffects(scene);
    if (!(*(u8 **)(scene + 0x10e0)))
        return;
    int i = 0;
    int max = 96 - CountMicrogameObjectOams(scene);
    time = 1;
    short y = scene[9] == 0 ? 0 : 192;
    short end = 192 - y;
    int n = *(int *)((*(u8 **)(scene + 0x10e0)) + 0xcc);
    if (n > max)
        n = max;
    u16 step = 120 / n;
    if (step <= 2)
        step = 2;
    for (i = 0; i < n; i++) {
        u8 *child = GetDisplayChild((*(u8 **)(scene + 0x10e0)), i);
        if (child)
            child = DynamicCast(child, gTypeInfoCDisplayObject, target_020c0588, -1);
        if (child) {
            unsigned random = NextMicrogameRandomValue(gRandom);
            SetControlVisibility(child, 1);
            *(short *)(child + 0x14) = random & 255;
            *(short *)(child + 0x16) = 0;
            UpdateSpriteIfActive(child + 0xc8, ((random >> 16) & 31) << 12);
            ClearMotion(child + 0x24);
            PushMotionKeyframe(child + 0x24, 0, -1, 0, y, 1, 0);
            PushMotionKeyframe(child + 0x24, time, -1, 0, y, 1, 1);
            PushMotionKeyframe(child + 0x24, (u16)(time + 120), -1,
                               (short)(((random >> 8) & 255) - 128), end, 1, 1);
            child[0x2c] |= 2;
            child[0x20] |= 128;
            child[0x20] &= ~16;
        }
        time += step;
    }
}