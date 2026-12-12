/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PopulateObjectAnimationSelector ov017_021fd148_usa_PopulateObjectAnimationSelector
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define MoveControlToControl target_0200ef78
#define MoveSpriteToObjectPos target_0200f144
#define CheckEditorLessonObjectives target_02206ca4
#define GetObjectAnimationByte target_02030fec
#define GetObjectAnimationByte16 target_02031458
#define GetSpriteTileNumber target_0200aa84
#define GetObjectFrameTiles_02031498 target_02031498
#define IsGraphicsToolUnlocked target_021ff7f0
#define GetObjectNameString target_02031018
#define ConstructImageBuffer target_01ff81c4
#define InitFramePreviewCanvas target_02035d60
#define SetEntryAnimation target_02011960
#define WritePackedTileRegion target_01ff8bc4
#define FillBufferRange target_01ff8398
#define FlushCopyGraphicsTiles target_020086d8
#define DrawSpriteText_020376c4 target_020376c4
#define LoadTwoResources target_0200136c
#define LoadScreenTilemap target_02009380
#define FillTilemapRange target_02008e20
#define RefreshObjectAnimationSelector_021fe400 target_021fe400
#define DestructImageBuffer target_01ff81fc
#define GetMessageString target_0200c3cc
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern int target_021a2ba4, target_021a2ba0, target_021a2c64;
extern u8 *target_021cb850;
extern u8 CheckEditorLessonObjectives[], target_021a0ad0[], target_02206dac[],
    target_021a0b0c[];
extern MemberCallbackRecord target_02205524[];
int GetObjectAnimationByte(u8 *, int), GetObjectAnimationByte16(u8 *, int, int),
    GetSpriteTileNumber(u8 *), GetObjectFrameTiles_02031498(u8 *, int, int, int),
    IsGraphicsToolUnlocked(u8 *, int, int);
u8 *GetObjectNameString(u8 *, int, int);
void ConstructImageBuffer(u8 *), InitFramePreviewCanvas(u8 *, int),
    SetSpriteAnimationIndex(u8 *, short), SetEntryAnimation(u8 *, int, int),
    WritePackedTileRegion(u8 *, int), FillBufferRange(u8 *, int),
    FlushCopyGraphicsTiles(int, u8 *, int, int), DrawSpriteText_020376c4(u8 *, u8 *, int),
    SetControlVisibility(u8 *, int), MoveControlToControl(u8 *, u8 *),
    LoadTwoResources(u8 *), LoadScreenTilemap(u8 *, u8 *, int, int),
    FillTilemapRange(u8 *, int), RefreshObjectAnimationSelector_021fe400(u8 *),
    MoveSpriteToObjectPos(u8 *, u8 *, int, int), DestructImageBuffer(u8 *);
}
struct Sprite {
  u8 body[0x164];
  unsigned short tile : 12;
  unsigned short palette : 4;
  u8 tail[10];
};
extern "C" u8 target_021cad24[];

extern "C" {
extern unsigned char target_021cad24[], target_021a2d24[];
}

extern "C" void
PopulateObjectAnimationSelector(u8 *s, int object,
                                                   int selected) {
  unsigned char **activeRecord = (unsigned char **)(target_021cad24 + 0xb2c);
  target_021a2ba4 = object;
  *(int *)(s + 0xfbd0) = selected;
  int style = GetObjectAnimationByte((*activeRecord), target_021a2ba4);
  u8 image[40];
  ConstructImageBuffer(image);
  InitFramePreviewCanvas(image, style);
  int i = 0;
  do {
    int count = GetObjectAnimationByte16((*activeRecord), target_021a2ba4, i);
    u8 *bank = s + 0x3688;
    u8 *icon = bank + (24 + i) * 0x170;
    u8 *button = bank + (20 + i) * 0x170;
    u8 *frames = (u8 *)(((Sprite *)bank) + 4 * i);
    if (count) {
      if (*(int *)(s + 0xfbd0) == -1)
        *(int *)(s + 0xfbd0) = i;
      if (target_021a2ba0 == -1)
        target_021a2ba0 = i;
    }
    SetSpriteAnimationIndex(button + 0xc8, (short)(style + 0x52));
    {
      int j = 0;
      do {
        SetEntryAnimation(frames + j * 0x170, 0, j < count ? 0 : 8);
      } while (++j < 4);
    }
    if (count) {
      SetSpriteAnimationIndex(icon + 0xc8, (short)(i + 0xa5));
      MemberCallbackRecord cb = target_02205524[24];
      cb.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(button + 0x6c) = cb;
      unsigned short tile = GetSpriteTileNumber(icon + 0xc8);
      if (count)
        WritePackedTileRegion(
            image, GetObjectFrameTiles_02031498((*activeRecord), target_021a2ba4, i, 0));
      else
        FillBufferRange(image, 0);
      FlushCopyGraphicsTiles(24, *(u8 **)(image + 4), tile * 128, *(int *)(image + 8));
    } else if (IsGraphicsToolUnlocked(s, target_021a2c64, i)) {
      SetSpriteAnimationIndex(icon + 0xc8, (short)(style + 0x56));
      *(MemberCallbackRecord *)(button + 0x6c) = target_020bfc00;
    } else {
      SetSpriteAnimationIndex(icon + 0xc8, (short)(style + 0x64));
      MemberCallbackRecord cb = target_02205524[52];
      cb.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(button + 0x6c) = cb;
    }
    {
      int j = 0;
      do {
        ((Sprite *)(frames + j * 0x170))->palette = 0;
      } while (++j < 4);
    }
    ((Sprite *)(button))->palette = 0;
    ((Sprite *)(icon))->palette = 0;
    u8 *name = count ? GetObjectNameString((*activeRecord), target_021a2ba4, i)
                     : (u8 *)GetMessageString(target_021a2760, 36);
    DrawSpriteText_020376c4(s + 0x3688 + (28 + i) * 0x170, name, 1);
  } while (++i < 4);
  SetControlVisibility(s + 0x6488, *(int *)(s + 0xfbd0) != -1);
  SetControlVisibility(s + 0x65f8, *(int *)(s + 0xfbd0) != -1);
  if (*(int *)(s + 0xfbd0) != -1) {
    u8 *button = s + 0x3688 + (20 + *(int *)(s + 0xfbd0)) * 0x170;
    MoveControlToControl(s + 0x6488, button);
    MoveControlToControl(s + 0x65f8, button);
  }
  LoadTwoResources(CheckEditorLessonObjectives);
  LoadScreenTilemap(target_021a0ad0, target_02206dac, 0, 0);
  FillTilemapRange(target_021a0b0c, 0);
  RefreshObjectAnimationSelector_021fe400(s);
  u8 *active = s + 0x3688 + (20 + *(int *)(s + 0xfbd0)) * 0x170;
  MoveSpriteToObjectPos(s + 0x6488, active, 8, 4);
  MoveSpriteToObjectPos(s + 0x65f8, active, 8, 4);
  DestructImageBuffer(image);
}
