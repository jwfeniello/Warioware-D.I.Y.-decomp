/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyCanvasLayerBuffer target_02012c1c
#define GetObjectAnimationByte16 target_02031458
#define DrawNumber target_02037970
#define GetFreeObjectTileCount target_0203135c
#define GetObjectFrameTileCount target_0203127c
#define RemoveObjectAnimationFrame target_02030404
#define PlaySoundEffect target_02005ba4
#define CopyTilemap target_02008fe0
#define DrawNumberAlt target_02037ad4
#define GetSpriteTileOffsetForEngine target_020168f8
#define RenderPreviousFrameOnionSkin target_021f2aa4
#define UpdateFrameIndicator target_021f3720
#define UpdateGraphicsToolControls target_021f37f0
#define UpdateGraphicsToolFrame target_021f388c
#define UpdateFrameAnimationControls target_021f3944
#define UpdateGraphicsFrameCountButton target_021f39f8
#define UpdateGraphicsMenuObjects target_021f3ae8
#define ResetGraphicsFrameAnim target_021f34a4
#define ResetAnimationTimer target_021f4238
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef int s32;

extern "C" {
int GetFreeObjectTileCount(void *m);
int GetObjectFrameTileCount(void *m, int a);
int GetObjectAnimationByte16(void *m, int a, int b);
void RemoveObjectAnimationFrame(void *m, int a, int b, int c);
void PlaySoundEffect(u8 *p, int v);
void CopyTilemap(void *w, int a, int b, u8 *c);
void DrawNumberAlt(void *w, int x, int y, int v, int s0, int s1);
void DrawNumber(void *w, int x, int y, int v, int s0, int s1);
void CopyCanvasLayerBuffer(u8 *dst, u8 *src);
void GetSpriteTileOffsetForEngine(u8 *p);
void RenderPreviousFrameOnionSkin(u8 *self);
void UpdateFrameIndicator(u8 *self);
void UpdateGraphicsToolControls(u8 *self);
void UpdateGraphicsToolFrame(u8 *self, int v);
void UpdateFrameAnimationControls(u8 *self);
void UpdateGraphicsFrameCountButton(u8 *self);
void UpdateGraphicsMenuObjects(u8 *self, int v);
void ResetGraphicsFrameAnim(u8 *self);
void ResetAnimationTimer(u8 *self);

extern void *target_021cb850;
extern int target_021a2bcc;
extern int target_021a2c8c;
extern int target_021a2c88;
extern u8 target_021a0ae4[];
}

struct Entry {
    u8 pad[0x38];
    s16 a, b;
    u8 rest[0xd8 - 0x3c];
};

#define SND(v) PlaySoundEffect(self + 0x2b64, (v))

extern "C" int ov017_021ede5c_usa_Function(u8 *self, u8 *p)
{
    void **gp = (void **)&target_021cb850;
    s32 v = *(s32 *)(p + 0xc);
    int n = v >> 12;
    int base = GetFreeObjectTileCount(*gp);
    int total = GetObjectFrameTileCount(*gp, target_021a2bcc);
    int cnt;


    if (total >= n && (n & 1))
        SND(0x27);
    u8 *w = target_021a0ae4;
    if (n > total)
        n = total;
    CopyTilemap(w, 3, 5, self + 0x2b50);
    DrawNumberAlt(w, 9, 7, base + n, 3, 0xf);
    DrawNumber(w, 0x11, 7, total - n, 3, 0xf);
    DrawNumber(w, 0x19, 7, base + total, 3, 0xf);
    if (*(s32 *)(p + 0xc) >= ((total + 0x1e) << 12)) {
        SND(0xa9);
        cnt = GetObjectAnimationByte16(*gp, target_021a2bcc, target_021a2c8c);
        if (self[0x1cda8] == 0 && target_021a2c88 != cnt - 1) {
            Entry *e = (Entry *)(self + 0xeff8);
            for (int i = target_021a2c88; i < cnt - 1;) {

                int k = i + 1;
                e[i].a = e[k].a;
                e[i].b = e[k].b;
                i = k;
            }
        }
        u8 *a = self + 0x1ce40;
        for (int i = target_021a2c88; i < cnt - 1; i++) {

            int k = i + 1;
            u8 *next = a + (k << 8);
            u8 *cur = a + (i << 8);
            int j;
            for (j = 0; j < 2; j++)
                CopyCanvasLayerBuffer(cur + (j << 7), next + (j << 7));
            CopyCanvasLayerBuffer(self + 0x1d440 + (i << 7), cur + (*(s32 *)(self + 0x1dd40) << 7));
            GetSpriteTileOffsetForEngine(self + 0x1ce04 + i * 12);
            CopyCanvasLayerBuffer(self + 0x1d6c0 + (i << 7), self + 0x1d6c0 + (k << 7));
        }
        RemoveObjectAnimationFrame(*gp, target_021a2bcc, target_021a2c8c, target_021a2c88);
        if (target_021a2c88 == cnt - 1)
            target_021a2c88 = target_021a2c88 - 1;
        if (GetObjectAnimationByte16(*gp, target_021a2bcc, target_021a2c8c) == 1) {
            if (self[0x1cdaa] != 0)
                self[0x1cdaa] = 0;
        }
        RenderPreviousFrameOnionSkin(self);
        UpdateFrameIndicator(self);
        UpdateGraphicsToolControls(self);
        UpdateGraphicsToolFrame(self, 1);
        UpdateFrameAnimationControls(self);
        UpdateGraphicsFrameCountButton(self);
        UpdateGraphicsMenuObjects(self, 0);
        ResetGraphicsFrameAnim(self);
        ResetAnimationTimer(self);
        return 1;
    }
    return 0;
}
