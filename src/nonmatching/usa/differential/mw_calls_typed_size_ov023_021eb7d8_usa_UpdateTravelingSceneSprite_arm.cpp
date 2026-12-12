/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTravelingSceneSprite ov023_021eb7d8_usa_UpdateTravelingSceneSprite
#define SetControlVisibility target_0200ea20
#define ApplySceneLayerStep_021ed7c4 target_021ed7c4
#define ApplySceneLayerStep_021ed69c target_021ed69c
#define SetAnimationIfChanged target_0200aa6c
#define LinearInterpolate target_0200c4b8
/* NAMES END */
typedef unsigned char u8;

extern "C" {
extern u8 target_021ee1d4[];
extern u8 target_021ee708[];
extern short target_020ba9c0[][2];
void ApplySceneLayerStep_021ed7c4(u8 *scene, int phase, u8 *steps, int count);
void ApplySceneLayerStep_021ed69c(u8 *scene, int phase, u8 *steps, int count);
void SetAnimationIfChanged(u8 *anim, int id);
void SetControlVisibility(u8 *sprite, int visible);
int LinearInterpolate(int t, int t0, int t1, int v0, int v1);
}

static inline short SinIdx(int a) { return target_020ba9c0[a >> 4][0]; }

#define S16(p, off) (*(short *)((p) + (off)))

extern "C" void UpdateTravelingSceneSprite(u8 *scene, int time)
{
    int frame = time >> 12;
    int phase;

    phase = frame;
    while (phase > 60)
        phase -= 60;
    ApplySceneLayerStep_021ed7c4(scene, phase, target_021ee1d4, 6);

    phase = frame;
    while (phase > 64)
        phase -= 60;
    ApplySceneLayerStep_021ed69c(scene, phase, target_021ee708, 13);

    if (frame >= 32 && frame <= 100) {
        int x = LinearInterpolate(frame, 32, 100, 272, -32);
        int angle = frame << 10; angle %= 65536; const short *e = target_020ba9c0[angle >> 4];
        SetControlVisibility(scene + 0x44314, 1);
        S16(scene, 0x4432a) = ((e[0] * 256) >> 16) + 97;
        S16(scene, 0x44328) = x;
    } else {
        SetControlVisibility(scene + 0x44314, 0);
    }

    if (frame > 18) {
        S16(scene, 0x44ea8) = 209;
        S16(scene, 0x44eaa) = 112;
        SetAnimationIfChanged(scene + 0x44f5c, 13);
    }
}
