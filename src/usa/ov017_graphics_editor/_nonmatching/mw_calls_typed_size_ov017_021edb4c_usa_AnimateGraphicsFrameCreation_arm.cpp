/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimateGraphicsFrameCreation ov017_021edb4c_usa_AnimateGraphicsFrameCreation
#define gGraphicsEditFrame target_021a2c88
#define gGraphicsEditObject target_021a2bcc
#define gGraphicsEditAnimation target_021a2c8c
#define gGraphicsEditTarget target_021a2c94
#define GetGraphicsEditTargetData target_021f5ec8
#define PlaySoundEffect target_02005ba4
#define DrawNumber target_02037970
#define CopyCanvasLayerBuffer target_02012c1c
#define gSaveManagerHigh target_021cad24
#define gMainBg1 target_021a0ae4
#define GetFreeObjectTileCount target_0203135c
#define GetObjectFrameTileCount target_0203127c
#define GetObjectArtFrameCount target_02031458
#define CopyTilemap target_02008fe0
#define DrawNumberAlt target_02037ad4
#define UploadTileLayer target_02016860
#define ReadPackedTileRegion target_01ff8ab0
#define AppendAnimationFrame target_0202eed8
#define ResetGraphicsCanvasForAssetType target_021e4ff0
#define UpdateFrameIndicator target_021f3720
#define UpdateFrameAddDeleteButtons target_021f37f0
#define UpdateFrameAnimationControls target_021f3944
#define UpdateFrameOverlayButton target_021f39f8
#define UpdateGraphicsMenuObjects target_021f3ae8
#define RenderPreviousFrameOnionSkin target_021f2aa4
#define ClearEditorUndo target_021f34a4
#define ResetAnimationTimer target_021f4238
#define gBgLayers target_021a0ad0
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 gSaveManagerHigh[], gMainBg1[];
extern int gGraphicsEditObject, gGraphicsEditFrame, gGraphicsEditAnimation, gGraphicsEditTarget;
unsigned short GetFreeObjectTileCount(u8 *), GetObjectFrameTileCount(u8 *, int);
int GetObjectArtFrameCount(u8 *, int, int);
u8 *GetGraphicsEditTargetData(u8 *, int, int);
void PlaySoundEffect(u8 *, int), CopyTilemap(u8 *, int, int, u8 *),
    DrawNumberAlt(u8 *, int, int, int, int, int),
    DrawNumber(u8 *, int, int, int, int, int), CopyCanvasLayerBuffer(u8 *, u8 *),
    UploadTileLayer(u8 *), ReadPackedTileRegion(u8 *, u8 *),
    AppendAnimationFrame(u8 *, int, int), ResetGraphicsCanvasForAssetType(u8 *, int, u8 *),
    UpdateFrameIndicator(u8 *), UpdateFrameAddDeleteButtons(u8 *), UpdateFrameAnimationControls(u8 *),
    UpdateFrameOverlayButton(u8 *), UpdateGraphicsMenuObjects(u8 *, int), RenderPreviousFrameOnionSkin(u8 *),
    ClearEditorUndo(u8 *), ResetAnimationTimer(u8 *);
}
extern "C" u8 gBgLayers[];

/* Step while a cel is added: counts its object points down from the free
 * ones, one a frame with a click, and 30 frames after the end adds a copy
 * of the current cel to the animation and selects it. Returns 1 when done.
 * */
extern "C" int AnimateGraphicsFrameCreation(u8 *s, u8 *b) {
  u8 **owner = (u8 **)(gSaveManagerHigh + 0xb2c);
  int timer = *(int *)(b + 12);
  int paid = timer >> 12;
  int have = GetFreeObjectTileCount(*owner);
  int cost = GetObjectFrameTileCount(*owner, gGraphicsEditObject);
  if (cost >= (timer >> 12) && (paid & 1))
    PlaySoundEffect(s + 0x2b64, 39);
  u8 *layer = gMainBg1;
  if (paid > cost)
    paid = cost;
  CopyTilemap(layer, 3, 5, s + 0x2b3c);
  DrawNumberAlt(layer, 9, 7, have - paid, 3, 15);
  DrawNumber(layer, 17, 7, cost - paid, 3, 15);
  DrawNumber(layer, 25, 7, have - cost, 3, 15);
  if (*(int *)(b + 12) >= (cost + 30) * 4096) {
    PlaySoundEffect(s + 0x2b64, 168);
    CopyCanvasLayerBuffer(
        s + 0x1d440 + gGraphicsEditFrame * 128,
        (s + 0x1ce40 + gGraphicsEditFrame * 256 + *(int *)(s + 0x1dd40) * 128));
    UploadTileLayer(s + 0x1ce04 + gGraphicsEditFrame * 12);
    ReadPackedTileRegion(
        (s + 0x1ce40 + gGraphicsEditFrame * 256 + *(int *)(s + 0x1dd40) * 128),
        GetGraphicsEditTargetData(s, gGraphicsEditTarget, gGraphicsEditFrame));
    AppendAnimationFrame(*owner, gGraphicsEditObject, gGraphicsEditAnimation);
    gGraphicsEditFrame =
        GetObjectArtFrameCount(*owner, gGraphicsEditObject, gGraphicsEditAnimation) - 1;
    ResetGraphicsCanvasForAssetType(s, gGraphicsEditFrame,
                    GetGraphicsEditTargetData(s, gGraphicsEditTarget, gGraphicsEditFrame));
    CopyCanvasLayerBuffer(
        s + 0x1d6c0 + gGraphicsEditFrame * 128,
        (s + 0x1ce40 + gGraphicsEditFrame * 256 + *(int *)(s + 0x1dd40) * 128));
    UpdateFrameIndicator(s);
    UpdateFrameAddDeleteButtons(s);
    UpdateFrameAnimationControls(s);
    UpdateFrameOverlayButton(s);
    UpdateGraphicsMenuObjects(s, 0);
    RenderPreviousFrameOnionSkin(s);
    ClearEditorUndo(s);
    ResetAnimationTimer(s);
    return 1;
  }
  return 0;
}