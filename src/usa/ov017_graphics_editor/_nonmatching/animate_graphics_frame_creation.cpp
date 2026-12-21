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