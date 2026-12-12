/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimateGraphicsFrameCreation ov017_021edb4c_usa_AnimateGraphicsFrameCreation
#define GetGraphicsEditTargetData target_021f5ec8
#define PlaySoundEffect target_02005ba4
#define DrawNumber target_02037970
#define CopyCanvasLayerBuffer target_02012c1c
#define GetFreeObjectTileCount target_0203135c
#define GetObjectFrameTileCount target_0203127c
#define GetObjectAnimationByte16 target_02031458
#define CopyTilemap target_02008fe0
#define DrawNumberAlt target_02037ad4
#define SetupSpriteTileOffset target_02016860
#define ReadPackedTileRegion target_01ff8ab0
#define AppendAnimationFrame target_0202eed8
#define ResetGraphicsCanvasForAssetType target_021e4ff0
#define UpdateFrameIndicator target_021f3720
#define UpdateGraphicsToolControls target_021f37f0
#define UpdateFrameAnimationControls target_021f3944
#define UpdateGraphicsFrameCountButton target_021f39f8
#define UpdateGraphicsMenuObjects target_021f3ae8
#define RenderPreviousFrameOnionSkin target_021f2aa4
#define ResetGraphicsFrameAnim target_021f34a4
#define ResetAnimationTimer target_021f4238
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 target_021cad24[], target_021a0ae4[];
extern int target_021a2bcc, target_021a2c88, target_021a2c8c, target_021a2c94;
unsigned short GetFreeObjectTileCount(u8 *), GetObjectFrameTileCount(u8 *, int);
int GetObjectAnimationByte16(u8 *, int, int);
u8 *GetGraphicsEditTargetData(u8 *, int, int);
void PlaySoundEffect(u8 *, int), CopyTilemap(u8 *, int, int, u8 *),
    DrawNumberAlt(u8 *, int, int, int, int, int),
    DrawNumber(u8 *, int, int, int, int, int), CopyCanvasLayerBuffer(u8 *, u8 *),
    SetupSpriteTileOffset(u8 *), ReadPackedTileRegion(u8 *, u8 *),
    AppendAnimationFrame(u8 *, int, int), ResetGraphicsCanvasForAssetType(u8 *, int, u8 *),
    UpdateFrameIndicator(u8 *), UpdateGraphicsToolControls(u8 *), UpdateFrameAnimationControls(u8 *),
    UpdateGraphicsFrameCountButton(u8 *), UpdateGraphicsMenuObjects(u8 *, int), RenderPreviousFrameOnionSkin(u8 *),
    ResetGraphicsFrameAnim(u8 *), ResetAnimationTimer(u8 *);
}
extern "C" u8 target_021a0ad0[];

extern "C" int AnimateGraphicsFrameCreation(u8 *s, u8 *b) {
  u8 **owner = (u8 **)(target_021cad24 + 0xb2c);
  int timer = *(int *)(b + 12);
  int paid = timer >> 12;
  int have = GetFreeObjectTileCount(*owner);
  int cost = GetObjectFrameTileCount(*owner, target_021a2bcc);
  if (cost >= (timer >> 12) && (paid & 1))
    PlaySoundEffect(s + 0x2b64, 39);
  u8 *layer = target_021a0ae4;
  if (paid > cost)
    paid = cost;
  CopyTilemap(layer, 3, 5, s + 0x2b3c);
  DrawNumberAlt(layer, 9, 7, have - paid, 3, 15);
  DrawNumber(layer, 17, 7, cost - paid, 3, 15);
  DrawNumber(layer, 25, 7, have - cost, 3, 15);
  if (*(int *)(b + 12) >= (cost + 30) * 4096) {
    PlaySoundEffect(s + 0x2b64, 168);
    CopyCanvasLayerBuffer(
        s + 0x1d440 + target_021a2c88 * 128,
        (s + 0x1ce40 + target_021a2c88 * 256 + *(int *)(s + 0x1dd40) * 128));
    SetupSpriteTileOffset(s + 0x1ce04 + target_021a2c88 * 12);
    ReadPackedTileRegion(
        (s + 0x1ce40 + target_021a2c88 * 256 + *(int *)(s + 0x1dd40) * 128),
        GetGraphicsEditTargetData(s, target_021a2c94, target_021a2c88));
    AppendAnimationFrame(*owner, target_021a2bcc, target_021a2c8c);
    target_021a2c88 =
        GetObjectAnimationByte16(*owner, target_021a2bcc, target_021a2c8c) - 1;
    ResetGraphicsCanvasForAssetType(s, target_021a2c88,
                    GetGraphicsEditTargetData(s, target_021a2c94, target_021a2c88));
    CopyCanvasLayerBuffer(
        s + 0x1d6c0 + target_021a2c88 * 128,
        (s + 0x1ce40 + target_021a2c88 * 256 + *(int *)(s + 0x1dd40) * 128));
    UpdateFrameIndicator(s);
    UpdateGraphicsToolControls(s);
    UpdateFrameAnimationControls(s);
    UpdateGraphicsFrameCountButton(s);
    UpdateGraphicsMenuObjects(s, 0);
    RenderPreviousFrameOnionSkin(s);
    ResetGraphicsFrameAnim(s);
    ResetAnimationTimer(s);
    return 1;
  }
  return 0;
}