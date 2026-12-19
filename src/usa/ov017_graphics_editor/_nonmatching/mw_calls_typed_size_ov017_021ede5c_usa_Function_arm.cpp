/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimateGraphicsFrameDeletion ov017_021ede5c_usa_Function
#define gGraphicsEditFrame target_021a2c88
#define gGraphicsEditObject target_021a2bcc
#define CopyCanvasLayerBuffer target_02012c1c
#define gGraphicsEditAnimation target_021a2c8c
#define GetObjectArtFrameCount target_02031458
#define DrawNumber target_02037970
#define GetFreeObjectTileCount target_0203135c
#define GetObjectFrameTileCount target_0203127c
#define RemoveObjectAnimationFrame target_02030404
#define PlaySoundEffect target_02005ba4
#define CopyTilemap target_02008fe0
#define DrawNumberAlt target_02037ad4
#define QueueTileLayerUpload target_020168f8
#define RenderPreviousFrameOnionSkin target_021f2aa4
#define UpdateFrameIndicator target_021f3720
#define UpdateFrameAddDeleteButtons target_021f37f0
#define UpdatePlayButtonIcon target_021f388c
#define UpdateFrameAnimationControls target_021f3944
#define UpdateFrameOverlayButton target_021f39f8
#define UpdateGraphicsMenuObjects target_021f3ae8
#define ClearEditorUndo target_021f34a4
#define ResetAnimationTimer target_021f4238
#define gSaveWriteRecord target_021cb850
#define gMainBg1 target_021a0ae4
/* NAMES END */
typedef unsigned char u8;
typedef signed short s16;
typedef int s32;

extern "C" {
int GetFreeObjectTileCount(void *m);
int GetObjectFrameTileCount(void *m, int a);
int GetObjectArtFrameCount(void *m, int a, int b);
void RemoveObjectAnimationFrame(void *m, int a, int b, int c);
void PlaySoundEffect(u8 *p, int v);
void CopyTilemap(void *w, int a, int b, u8 *c);
void DrawNumberAlt(void *w, int x, int y, int v, int s0, int s1);
void DrawNumber(void *w, int x, int y, int v, int s0, int s1);
void CopyCanvasLayerBuffer(u8 *dst, u8 *src);
void QueueTileLayerUpload(u8 *p);
void RenderPreviousFrameOnionSkin(u8 *self);
void UpdateFrameIndicator(u8 *self);
void UpdateFrameAddDeleteButtons(u8 *self);
void UpdatePlayButtonIcon(u8 *self, int v);
void UpdateFrameAnimationControls(u8 *self);
void UpdateFrameOverlayButton(u8 *self);
void UpdateGraphicsMenuObjects(u8 *self, int v);
void ClearEditorUndo(u8 *self);
void ResetAnimationTimer(u8 *self);

extern void *gSaveWriteRecord;
extern int gGraphicsEditObject;
extern int gGraphicsEditAnimation;
extern int gGraphicsEditFrame;
extern u8 gMainBg1[];
}

struct Entry {
    u8 pad[0x38];
    s16 a, b;
    u8 rest[0xd8 - 0x3c];
};

#define SND(v) PlaySoundEffect(self + 0x2b64, (v))

/* Step while a cel is deleted: counts its object points back to the free
 * ones, then moves the cels behind it up, in the editor and in the game,
 * and selects the one that took its place. Returns 1 when done. */
extern "C" int AnimateGraphicsFrameDeletion(u8 *self, u8 *p)
{
    void **gp = (void **)&gSaveWriteRecord;
    s32 v = *(s32 *)(p + 0xc);
    int n = v >> 12;
    int base = GetFreeObjectTileCount(*gp);
    int total = GetObjectFrameTileCount(*gp, gGraphicsEditObject);
    int cnt;

    if (total >= n && (n & 1))
        SND(0x27);
    u8 *w = gMainBg1;
    if (n > total)
        n = total;
    CopyTilemap(w, 3, 5, self + 0x2b50);
    DrawNumberAlt(w, 9, 7, base + n, 3, 0xf);
    DrawNumber(w, 0x11, 7, total - n, 3, 0xf);
    DrawNumber(w, 0x19, 7, base + total, 3, 0xf);
    if (*(s32 *)(p + 0xc) >= ((total + 0x1e) << 12)) {
        SND(0xa9);
        cnt = GetObjectArtFrameCount(*gp, gGraphicsEditObject, gGraphicsEditAnimation);
        if (self[0x1cda8] == 0 && gGraphicsEditFrame != cnt - 1) {
            Entry *e = (Entry *)(self + 0xeff8);
            for (int i = gGraphicsEditFrame; i < cnt - 1;) {

                int k = i + 1;
                e[i].a = e[k].a;
                e[i].b = e[k].b;
                i = k;
            }
        }
        u8 *a = self + 0x1ce40;
        for (int i = gGraphicsEditFrame; i < cnt - 1; i++) {

            int k = i + 1;
            u8 *next = a + (k << 8);
            u8 *cur = a + (i << 8);
            int j;
            for (j = 0; j < 2; j++)
                CopyCanvasLayerBuffer(cur + (j << 7), next + (j << 7));
            CopyCanvasLayerBuffer(self + 0x1d440 + (i << 7), cur + (*(s32 *)(self + 0x1dd40) << 7));
            QueueTileLayerUpload(self + 0x1ce04 + i * 12);
            CopyCanvasLayerBuffer(self + 0x1d6c0 + (i << 7), self + 0x1d6c0 + (k << 7));
        }
        RemoveObjectAnimationFrame(*gp, gGraphicsEditObject, gGraphicsEditAnimation, gGraphicsEditFrame);
        if (gGraphicsEditFrame == cnt - 1)
            gGraphicsEditFrame = gGraphicsEditFrame - 1;
        if (GetObjectArtFrameCount(*gp, gGraphicsEditObject, gGraphicsEditAnimation) == 1) {
            if (self[0x1cdaa] != 0)
                self[0x1cdaa] = 0;
        }
        RenderPreviousFrameOnionSkin(self);
        UpdateFrameIndicator(self);
        UpdateFrameAddDeleteButtons(self);
        UpdatePlayButtonIcon(self, 1);
        UpdateFrameAnimationControls(self);
        UpdateFrameOverlayButton(self);
        UpdateGraphicsMenuObjects(self, 0);
        ClearEditorUndo(self);
        ResetAnimationTimer(self);
        return 1;
    }
    return 0;
}
