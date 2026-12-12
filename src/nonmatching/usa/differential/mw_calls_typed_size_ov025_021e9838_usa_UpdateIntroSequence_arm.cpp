/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateIntroSequence_021e9838 ov025_021e9838_usa_UpdateIntroSequence
#define StartWidgetMotionDefault target_0200d75c
#define SetControlVisibility target_0200ea20
#define gScreens target_020c94f4
#define LoadTileResourceAt target_02008fac
#define CopyTilemapRectangle target_0200906c
#define UpdateAnimationTimer target_0200d814
#define gMainBg1 target_021a0ae4
#define gSubBg1 target_021a0b34
#define LoadPaletteFromBuffer target_02007b0c
#define SetSpriteAnimationIndex target_0200aa2c
#define gPlayTempo target_020c0b70
#define gPalettes target_021a0a6c
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadSceneBackgroundCharData target_02008a28
#define PushAnimationKeyframe target_0200d7bc
#define _s32_div_f target_020b3f68
#define SetWidgetSpritePriority target_0200a90c
#define PlaySoundIfEnabled target_02005b84
#define PlaySoundEffect target_02005ba4
#define StartInterpolationReversed target_0200c558
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;

extern "C" {
extern u8 *gPlayTempo;
extern u8 gScreens[];
extern u8 gPalettes[];
extern u8 target_021a0af8[];
extern u8 target_021a0b48[];
extern u8 gMainBg1[];
extern u8 gSubBg1[];
extern u8 target_021f098c[];
extern u8 target_021f0e10[];
int GetSpriteShapeSizeIndex(int id);
void LoadPaletteFromBuffer(u8 *slot, u8 *data, int flag);
void LoadTileResourceAt(u8 *a, int b, u8 *c);
void LoadSceneBackgroundCharData(int id, u8 *data, int a, int b);
void CopyTilemapRectangle(u8 *a, int b, int c, int d, int e, u8 *f, int g, int h);
void UpdateAnimationTimer(u8 *p);
void StartWidgetMotionDefault(u8 *p, int a, int b, int c, int d, int e);
void PushAnimationKeyframe(u8 *p, int a, int b, int c, int d, int e, int f, int g);
int _s32_div_f(int id, u8 *table);
void SetControlVisibility(u8 *sprite, int visible);
void SetSpriteAnimationIndex(u8 *anim, int id);
void SetWidgetSpritePriority(u8 *anim);
void PlaySoundIfEnabled(u8 *p, int v);
void PlaySoundEffect(u8 *p, int v);
int StartInterpolationReversed(int t, int t0, int t1, int v0, int v1);
}

#define I32(p, off) (*(int *)((p) + (off)))
#define S16(p, off) (*(short *)((p) + (off)))
#define SLOT(id) (gPalettes + GetSpriteShapeSizeIndex(id) * 12)
#define TEXT(id) ((u16)_s32_div_f((id), gPlayTempo))

extern "C" int UpdateIntroSequence_021e9838(u8 *self, int time)
{
    int frame = time >> 12;
    int i;

    if (I32(self, 0x44fe4) == 0 && frame > 0x3d) {
        u8 *line;
        I32(self, 0x44fe4) = 1;
        LoadPaletteFromBuffer(SLOT(0x14), target_021f098c, 0);
        LoadPaletteFromBuffer(SLOT(0x24), target_021f098c, 0);
        LoadTileResourceAt(target_021a0af8, 0, self + 0x427cc);
        LoadTileResourceAt(target_021a0b48, 0, self + 0x427e0);
        LoadSceneBackgroundCharData(0x36, target_021f0e10, 0, 1);

        line = self + 0x42ef0;
        S16(self, 0x42ee0) = 0;
        S16(self, 0x42ee2) = 0;
        UpdateAnimationTimer(line);
        StartWidgetMotionDefault(line, TEXT(0x3840), -1, -32, -32, 0);
        StartWidgetMotionDefault(line, TEXT(0x4dd0), 1, -22, 0x7f, 1);
        StartWidgetMotionDefault(line, TEXT(0x6018), 1, 0x70, 0x7f, 1);
        PushAnimationKeyframe(line, TEXT(0x6090), 2, 0x6e, 0x7d, 4, 1, 0x117);
        StartWidgetMotionDefault(line, TEXT(0x6720), 2, 0x73, 0x45, 4);
        StartWidgetMotionDefault(line, TEXT(0x6978), 2, 0x73, 0x45, 2);
        StartWidgetMotionDefault(line, TEXT(0x6e28), 2, 0x78, 0x7d, 2);
        StartWidgetMotionDefault(line, TEXT(0x6ea0), 4, 0x78, 0x7d, 2);
        StartWidgetMotionDefault(line, TEXT(0x7788), 4, 0x78, 0x7d, 2);
        StartWidgetMotionDefault(line, TEXT(0x7800), 5, 0x78, 0x7d, 2);
        self[0x42ef8] &= ~2;
        SetControlVisibility(self + 0x42ecc, 1);

        line = self + 0x434b0;
        S16(self, 0x434a0) = 0;
        S16(self, 0x434a2) = 0;
        UpdateAnimationTimer(line);
        StartWidgetMotionDefault(line, TEXT(0x3840), 0, -22, 0x7d, 4);
        StartWidgetMotionDefault(line, TEXT(0x4650), 0, 0x78, 0x7d, 0);
        StartWidgetMotionDefault(line, TEXT(0x6ea0), -1, -32, -32, 0);
        self[0x434b8] &= ~2;
        SetControlVisibility(self + 0x4348c, 1);

        UpdateAnimationTimer(self + 0x43900);
        SetSpriteAnimationIndex(self + 0x439a4, 0x11);
        SetWidgetSpritePriority(self + 0x439a4);
        S16(self, 0x438f0) = 0x80;
        S16(self, 0x438f2) = 0x3c;
        SetControlVisibility(self + 0x438dc, 0);

        UpdateAnimationTimer(self + 0x43d50);
        SetSpriteAnimationIndex(self + 0x43df4, 0x15);
        S16(self, 0x43d40) = 0x200;
        S16(self, 0x43d42) = 0x63;
        SetControlVisibility(self + 0x43d2c, 1);

        for (i = 0; i < 3; i++)
            SetControlVisibility(self + 0x43e9c + i * 0x170, 1);
        SetControlVisibility(self + 0x42d5c, 1);
        SetControlVisibility(self + 0x43a4c, 1);
        SetControlVisibility(self + 0x43bbc, 1);
        self[0x44fe3] = 0;
        self[0x44ff8] = 0;
    }

    switch (I32(self, 0x44fe4)) {
    case 0:
        if (frame > 0x3c) {
            I32(gScreens, 0x10) |= 2;
            I32(gScreens, 0x138) |= 2;
            CopyTilemapRectangle(gMainBg1, 0, 0, 0x40, 0x18, self + 0x42380, 0, 0);
            CopyTilemapRectangle(gSubBg1, 0, 0, 0x40, 0x18, self + 0x423e4, 0, 0);
            LoadTileResourceAt(target_021a0af8, 0, self + 0x42394);
            LoadTileResourceAt(target_021a0b48, 0, self + 0x423f8);
        } else if (frame > 9) {
            LoadTileResourceAt(target_021a0af8, 0, self + 0x42358);
            LoadTileResourceAt(target_021a0b48, 0, self + 0x423bc);
        }
        break;
    case 1: {
        int pos;
        if (frame > 0xb4) {
            SetControlVisibility(self + 0x438dc, 1);
            if (self[0x44fe3] == 0) {
                PlaySoundIfEnabled(self + 0x411c8, 0x1ee);
                self[0x44fe3] = 1;
            }
        }
        if (frame >= 0x14b && frame <= 0x1a4) {
            I32(self, 0x44fdc) = StartInterpolationReversed(frame, 0x14b, 0x1a4, 0, 0x180000);
            if (self[0x44ff8] == 0) {
                PlaySoundEffect(self + 0x44ff0, 0x118);
                self[0x44ff8] = 1;
            }
        }
        pos = I32(self, 0x44fdc) >> 12;
        if (pos <= 0x100) {
            I32(gScreens, 0xbc) = pos;
            I32(gScreens, 0x1e4) = pos;
        } else {
            I32(gScreens, 0xbc) = pos - 0x100;
            I32(gScreens, 0x1e4) = pos - 0x100;
            CopyTilemapRectangle(gMainBg1, 0, 0, 0x30, 0x18, self + 0x42380, 0x20, 0);
            CopyTilemapRectangle(gSubBg1, 0, 0, 0x30, 0x18, self + 0x423e4, 0x20, 0);
        }
        pos = I32(self, 0x44fdc) >> 12;
        S16(self, 0x438f0) = 0x80 - pos;
        S16(self, 0x43d40) = 0x200 - pos;
        for (i = 0; i < 3; i++)
            S16(self + i * 0x170, 0x43eb0) = i * 8 + 0x8e - pos;
        break;
    }
    }

    return frame >= 0x1a4;
}
