/* ov025 021edacc: timed intro sequence step (hand written from retail disassembly). */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetControlVisibility target_0200ea20
#define StartWidgetMotionDefault target_0200d75c
#define UpdateAnimationTimer target_0200d814
#define LoadSceneResourceMemory target_0200b1c0
#define SetSpriteAnimationIndex target_0200aa2c
#define PushAnimationKeyframe target_0200d7bc
#define PlaySoundIfEnabled target_02005b84
#define gPlayTempo target_020c0b70
#define gTouchInput target_020c97d8
#define gRandom target_01ffe200
#define gPalettes target_021a0a6c
#define gScreens target_020c94f4
#define GetInputStateByte810 target_020059d8
#define _s32_div_f target_020b3f68
#define PlaySoundEffect target_02005ba4
#define RandomRangeInclusive_01ff80b4 target_01ff80b4
#define SetSpritePosition_021e982c target_021e982c
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadPaletteFromBuffer target_02007b0c
#define LoadSpriteTileResource target_021ef858
#define LoadSceneSpriteTiles target_021ef5d0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

extern "C" {
extern s32 gPlayTempo;
extern u8 gTouchInput[];
extern u8 gRandom[];
extern s16 target_021efd88[];
extern s16 target_021efd90[];
extern u8 gPalettes[];
extern u8 target_021f0d2c[];
extern u8 target_021f0a4c[];
extern u8 target_021a0b70[];
extern u8 target_021f765c[];
extern u8 target_021f1858[];
extern u8 target_021f3310[];
extern u8 gScreens[];

s32 GetInputStateByte810(void *p);
void UpdateAnimationTimer(void *p);
s32 _s32_div_f(s32 a, s32 b);
void StartWidgetMotionDefault(void *p, u16 v, s32 a, s32 b, s32 c, s32 d);
void PushAnimationKeyframe(void *p, u16 v, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
void SetControlVisibility(void *p, s32 v);
void PlaySoundEffect(void *p, s32 v);
void PlaySoundIfEnabled(void *p, s32 v);
s32 RandomRangeInclusive_01ff80b4(void *p, s32 lo, s32 hi);
void SetSpritePosition_021e982c(void *p, s32 a, s32 b);
s32 GetSpriteShapeSizeIndex(s32 v);
void LoadPaletteFromBuffer(void *p, void *q, s32 v);
void LoadSceneResourceMemory(void *p, s32 a, void *q, s32 b, s32 c);
void SetSpriteAnimationIndex(void *p, s16 v);
void LoadSpriteTileResource(void *p);
void LoadSceneSpriteTiles(void *p);

void ov025_021edacc_usa_Function(u8 *self, s32 time);
}

#define AT(T, off) (*(T *)(self + (off)))
#define G32(off) (*(s32 *)(gScreens + (off)))
#define SCALE(v) ((u16)_s32_div_f((v), gPlayTempo))
#define LOAD_SLOT(n, ref) \
    LoadPaletteFromBuffer(gPalettes + GetSpriteShapeSizeIndex(n) * 0xc, (ref), 0)

void ov025_021edacc_usa_Function(u8 *self, s32 time) {
    s32 sec = time >> 12;
    s32 shift = 0;
    s32 state = AT(s32, 0x44fe8);

    if (state == 0) {
        if (sec >= 0x6e)
            shift = -((sec - 0x6e) * 8);
    } else if (state == 1) {
        s32 t = sec - 0x76;
        if (AT(u8, 0x44fec) == 0 && GetInputStateByte810(gTouchInput) != 0) {
            s32 order[4];
            s32 i;
            AT(s16, 0x44470) = 0;
            AT(s16, 0x44472) = 0;
            UpdateAnimationTimer(self + 0x44480);
            StartWidgetMotionDefault(self + 0x44480, SCALE(0), 0x14, 0xc0, 0x54, 1);
            StartWidgetMotionDefault(self + 0x44480, SCALE(0x708), 0x14, 0xc0, 0x18, 0);
            AT(u8, 0x44488) &= ~2;
            SetControlVisibility(self + 0x4445c, 1);
            PlaySoundEffect(self + 0x44ff0, 0x11f);
            for (i = 0; i < 4; i++)
                order[i] = i;
            for (i = 0; i < 4; i++) {
                s32 j = RandomRangeInclusive_01ff80b4(gRandom, 0, 3);
                s32 tmp = order[i];
                order[i] = order[j];
                order[j] = tmp;
            }
            for (i = 0; i < 4; i++) {
                u8 *obj = self + 0x442ec + (i + 2) * 0x170;
                s32 base;
                s32 k;
                SetSpritePosition_021e982c(obj, 0, 0);
                UpdateAnimationTimer(obj + 0x24);
                StartWidgetMotionDefault(obj + 0x24, SCALE(0), -1, -0x40, -0x40, 0);
                base = order[i] << 4;
                for (k = 0; k < 5; k++) {
                    PushAnimationKeyframe(obj + 0x24, SCALE((base + k * 0x3c) * 0x78), 0x13,
                                    target_021efd90[i], target_021efd88[i], 1, 1, 0x120);
                }
                obj[0x2c] &= ~2;
                SetControlVisibility(obj, 1);
            }
            AT(u8, 0x44fec) = 1;
        }
        if (t >= 0xe6)
            shift = -((t - 0xe6) * 8);
    }

    state = AT(s32, 0x44fe8);
    if (state == 0) {
        if (sec >= 0x76) {
            s32 i;
            LOAD_SLOT(0x18, target_021f0d2c);
            LOAD_SLOT(0x28, target_021f0d2c);
            LoadSceneResourceMemory(target_021a0b70, 0x30, target_021f765c, 0, 1);
            SetControlVisibility(self + 0x42ecc, 0);
            AT(s16, 0x44300) = 0;
            AT(s16, 0x44302) = 0;
            UpdateAnimationTimer(self + 0x44310);
            StartWidgetMotionDefault(self + 0x44310, SCALE(0), 0, -0x16, 0x7d, 0);
            PushAnimationKeyframe(self + 0x44310, SCALE(0x690), 0, -0x16, 0x7d, 4, 1, 0x118);
            StartWidgetMotionDefault(self + 0x44310, SCALE(0x29b8), 0, 0xc8, 0x7d, 4);
            StartWidgetMotionDefault(self + 0x44310, SCALE(0x2a30), -1, -0x40, -0x40, 0);
            AT(u8, 0x44318) &= ~2;
            SetControlVisibility(self + 0x442ec, 1);
            SetSpriteAnimationIndex(self + 0x44c54, 0xc);
            AT(s16, 0x44ba0) = 0x30;
            AT(s16, 0x44ba2) = 0x14;
            SetControlVisibility(self + 0x44b8c, 1);
            SetSpriteAnimationIndex(self + 0x44dc4, 0xd);
            AT(s16, 0x44d10) = 0x60;
            AT(s16, 0x44d12) = 0x15;
            SetControlVisibility(self + 0x44cfc, 1);
            SetSpriteAnimationIndex(self + 0x44f34, (s16)(AT(s32, 0x411f4) + 0xe));
            AT(s16, 0x44e80) = 0x78;
            AT(s16, 0x44e82) = 0x14;
            SetControlVisibility(self + 0x44e6c, 1);
            SetControlVisibility(self + 0x4303c, 0);
            for (i = 0; i < 3; i++)
                SetControlVisibility(self + 0x4290c + i * 0x170, 0);
            SetControlVisibility(self + 0x42d5c, 0);
            SetControlVisibility(self + 0x43a4c, 0);
            SetControlVisibility(self + 0x43bbc, 0);
            G32(0xbc) = 0;
            G32(0x1e4) = 0;
            LoadSpriteTileResource(self);
            G32(0x190) = 0;
            AT(s32, 0x44fe8) = 1;
            PlaySoundIfEnabled(self + 0x411c8, 0x1f7);
        }
    } else if (state == 1) {
        if (sec >= 0x166) {
            s32 i;
            LOAD_SLOT(0x18, target_021f0a4c);
            LOAD_SLOT(0x28, target_021f0a4c);
            LoadSceneResourceMemory(target_021a0b70, 0x10, target_021f1858, 0, 1);
            LoadSceneResourceMemory(target_021a0b70, 0x20, target_021f3310, 0, 1);
            for (i = 0; i < 9; i++)
                SetControlVisibility(self + 0x442ec + i * 0x170, 0);
            for (i = 0; i < 4; i++)
                UpdateAnimationTimer(self + 0x442ec + (i + 2) * 0x170 + 0x24);
            AT(s16, 0x42ee0) = 0;
            AT(s16, 0x42ee2) = 0;
            UpdateAnimationTimer(self + 0x42ef0);
            StartWidgetMotionDefault(self + 0x42ef0, SCALE(0), 4, -0x16, 0x7d, 0);
            StartWidgetMotionDefault(self + 0x42ef0, SCALE(0xe10), 4, -0x16, 0x7d, 4);
            StartWidgetMotionDefault(self + 0x42ef0, SCALE(0x1ba8), 4, 0x78, 0x7d, 4);
            AT(u8, 0x42ef8) &= ~2;
            SetControlVisibility(self + 0x42ecc, 1);
            LoadSceneSpriteTiles(self);
            AT(u8, 0x44fed) = 1;
            for (i = 0; i < 3; i++)
                SetControlVisibility(self + 0x4290c + i * 0x170, 1);
            SetControlVisibility(self + 0x42d5c, 1);
            SetControlVisibility(self + 0x43a4c, 1);
            SetControlVisibility(self + 0x43bbc, 1);
            G32(0x190) = 1;
            AT(s32, 0x44fe8) = 2;
            PlaySoundIfEnabled(self + 0x411c8, 0x1f8);
        }
    }

    if (shift > 0)
        shift = 0;
    if (shift < -16)
        shift = -16;
    G32(0x118) = 2;
    G32(0x11c) = 0x16;
    G32(0x12c) = shift;
    G32(0x240) = 2;
    G32(0x244) = 0x16;
    G32(0x254) = shift;
}
