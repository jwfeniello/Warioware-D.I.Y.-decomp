/* Routines of src/usa/main/graphics that other sources call.
 *
 * Declared here once for the sources that call them. Each name maps to its
 * link name through the source's NAMES block (data/link_names.tsv,
 * scripts/src_layout.py); the comment after a declaration is its address.
 * The types are plain C types: a source that sees one of these through a
 * type of its own (a struct view) keeps its own declaration. src/README.md
 * explains these headers.
 *
 * C and C++ compatible. */
#ifndef WWDIY_DECLS_MAIN_GRAPHICS_H
#define WWDIY_DECLS_MAIN_GRAPHICS_H
#include "wwdiy/types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Routines, by address. */
u8 *Get4bppTiledPixelAddress(u8 *pixels, int x, int y, int widthTiles); /* 0x0200811c */
void UploadSpriteTilesToVram(int target, u8 *pixels, int offset, int size, int extra); /* 0x020087c8 */
void LoadCharacterGraphicsFile(int target, u8 *file, int b, int c); /* 0x020088e0 */
void LoadCharacterGraphicsMemory(int target, const void *chars, int offset, int compressed); /* 0x02008a28 */
int GetGraphicsTileBase(int target); /* 0x02008ac0 */
void ConstructTilemap(void *); /* 0x02008c18 */
void *DestructTilemap(void *tilemap); /* 0x02008c44 */
void SetTilemapFormatAndSize(void *a, int b, int c); /* 0x02008ddc */
void FillTilemapRange(void *a, int b); /* 0x02008e20 */
void FillTilemapCells(void *map, int offset, unsigned short value, unsigned short size); /* 0x02008e38 */
void FillTileRect_02008ec0(u8 *, int, int, int, int, int); /* 0x02008ec0 */
void CopyTilemap(void *dst, s32 x, s32 y, void *src); /* 0x02008fe0 */
void FillTilemapSequence(void *map, int x, int y, int tile, int width, int height); /* 0x02009770 */
void ResetBackgroundLayers(void *a); /* 0x02009b20 */
void ClearAllBgLayers(void *); /* 0x02009b8c */
int GetBackgroundLayerIndex(unsigned int target); /* 0x02009c9c */
void *GetBackgroundMapAddress(unsigned int target); /* 0x02009d54 */
void DestructSpriteImage(void *image); /* 0x02009ec8 */
void UpdateSpriteImageMatrix(void *p); /* 0x0200a90c */
void SetSpriteAnimationIndex(unsigned char *image, int animation); /* 0x0200aa2c */
void SetSpriteAnimationIfChanged(void *image, int animation); /* 0x0200aa6c */
// (image): the OBJ character number of the sprite image's first tile.
int GetSpriteTileNumber(u8 *image); /* 0x0200aa84 */
void FinishSpriteImageAnimation(void *); /* 0x0200ac00 */
void LoadObjCharFile(int a, void *b, int c, int d); /* 0x0200aff0 */
void QueueObjCharData(void *system, int engine, void *source, int offset, int compressed); /* 0x0200b1c0 */
void *LoadCellBankFile(int *palette, u8 *file, int v); /* 0x0200b288 */
void *LoadCellBankFromMemory(int *cells, unsigned char *file, int compressed); /* 0x0200b2f4 */
void *LoadAnimationBankFile(int *characters, u8 *file, int v); /* 0x0200b360 */
void *LoadAnimationBankFromMemory(int *animations, unsigned char *file, int compressed); /* 0x0200b3cc */
int MeasureTextLine(const void *font, int spacing, const char *input, const char **next); /* 0x0200b678 */
int GetTextMaxLineWidth(u32 font, int a, char *s); /* 0x0200b738 */
void HandleTextColorModeTag(unsigned short tag, void *info); /* 0x0200b8a0 */
void ExpandTextMarkers(void *message, int text); /* 0x0200c084 */
void LoadMessageBank(void *bank, int number); /* 0x0200c2e0 */
int GetMessageString(u8 *bank, int message); /* 0x0200c3cc */
int LinearInterpolate(int time, int start, int end, int from, int to); /* 0x0200c4b8 */
int InterpolateQuadratic(int x, int start, int end, int first, int last); /* 0x0200c4e8 */
int CubicInterpolate(int x, int start, int end, int first, int last); /* 0x0200c51c */
int InterpolateQuadraticOut(int time, int start, int end, int from, int to); /* 0x0200c558 */
int DestructMotion(void *motion); /* 0x0200cd04 */
void SeekKeyframeToEnd(unsigned char *motion); /* 0x0200d3d8 */
void JumpMotionToEnd(u8 *animation); /* 0x0200d49c */
void PushAnimationChangeKeyframe(void *motion, int frame, int animation); /* 0x0200d730 */
/* Adds a key frame to a motion record: at frame `time` the control is at
 * (x, y). The last argument is probably the easing. */
void PushShownMotionKeyframe(u8 *motion, s32 time, s32 a, s32 x, s32 y, s32 mode); /* 0x0200d75c */
/* As StartWidgetMotionDefault (a key frame: at frame `time` the control is
 * at (x, y)) with one more argument. */
void PushMotionKeyframe(unsigned char *motion, int time, int animation, int x, int y, int curve, int flags); /* 0x0200d78c */
/* (motion, time, animation, x, y, curve, flags, sound) */
void PushAnimationKeyframe(void *motion, unsigned short time, short animation, short x, short y, unsigned char curve, unsigned char flags, short sound); /* 0x0200d7bc */
void ClearMotion(unsigned char *motion); /* 0x0200d814 */
void SetMotionHop(u8 *motion, int height); /* 0x0200d840 */
int GetTouchXOnDisplayObject(...); /* 0x0200e268 */
int GetTouchYOnDisplayObject(...); /* 0x0200e290 */
void JumpObjectMotionToEnd(void *control); /* 0x0200e360 */
void JumpObjectMotionToStart(void *button); /* 0x0200e47c */
void JumpObjectMotionToForwardEnd(void *control); /* 0x0200e4a4 */
void SetMotionOffset(void *control, short x, short y); /* 0x0200e560 */
void InvokeWidgetCallback(void *obj); /* 0x0200e814 */ /* the `step` callback */
void SetControlVisibility(void *control, int visible); /* 0x0200ea20 */
void SetMotionReverse(void *control, int active); /* 0x0200ee2c */
void MoveMotionIntoPosition(void *a); /* 0x0200ee98 */
s32 GetDisplayObjectX(void *control); /* 0x0200eed4 */
s32 GetDisplayObjectY(void *control); /* 0x0200eeec */
void PlaceDisplayObject(void *control, s32 x, s32 y); /* 0x0200ef44 */
void PlaceDisplayObjectAt(void *control, void *target); /* 0x0200ef78 */
void MoveDisplayObjectBy(void *object, s32 dx, s32 dy, s32 frames, s32 curve); /* 0x0200efac */
void MoveDisplayObjectTo(void *control, s32 x, s32 y, s32 frames, s32 curve); /* 0x0200f084 */
void MoveDisplayObjectToObject(void *sprite, void *target, s32 frames, s32 curve); /* 0x0200f144 */
void StartMotionDelay(void *control, int animation); /* 0x0200f274 */
void ConstructDisplayContainer(void *list); /* 0x0200fe84 */
void *ConstructDisplayContainerB(void *); /* 0x0200feb4 */

#ifdef __cplusplus
}
#endif

#endif
