/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowObjectAnimationFrames ov017_021ff4e0_usa_ShowObjectAnimationFrames
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define GetObjectAnimationByte16 target_02031458
#define GetObjectAnimationByte15 target_020310a4
#define SetWidgetPosition target_0200e560
#define IsObjectSlotUsed target_02030964
#define CountObjectAnimations target_02031408
#define GetObjectAnimationCapacity target_02031200
#define GetFreeObjectTileCount target_0203135c
#define SetEntryAnimation target_02011960
#define MoveControlToControl target_0200ef78
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 target_021cad24[];
extern int target_021a2ba4, target_021a2c64, target_021a2ba0;
int IsObjectSlotUsed(u8 *, int), GetObjectAnimationByte16(u8 *, int, int),
    CountObjectAnimations(u8 *, int), GetObjectAnimationCapacity(u8 *, int, int);
unsigned short GetFreeObjectTileCount(u8 *);
void SetEntryAnimation(u8 *, int, int), SetControlVisibility(u8 *, int),
    MoveControlToControl(u8 *, u8 *);
}
struct Flag {
  u8 low : 7, disabled : 1;
};
struct Widget {
  u8 pad[200], image[168];
};
extern "C" {
int GetObjectAnimationByte15(u8 *, int, int);
extern short target_022010ac[];
void SetSpriteAnimationIndex(u8 *, short), SetWidgetPosition(u8 *, short, short);
}

extern "C" void ShowObjectAnimationFrames(u8 *scene,
                                                             int style) {
  u8 **owner = (u8 **)(target_021cad24 + 0xb2c);
  int frames = GetObjectAnimationByte16(*owner, *(int *)(scene + 0xfbd4),
                               *(int *)(scene + 0xfbd0));
  scene[0xfbc8] = frames >= 2;
  SetControlVisibility(scene + 0xafb0, frames != 0);
  *(int *)(scene + 0xafbc) = -32768;
  SetWidgetPosition(scene + 0xafb0, 104, 94);
  {
    short style = ((short *)target_022010ac)[(GetObjectAnimationByte15(
        *owner, *(int *)(scene + 0xfbd4), *(int *)(scene + 0xfbd0)))];
    SetSpriteAnimationIndex(scene + 0xc310, style);
  }
  for (int i = 0; i < 4; i++)
    SetSpriteAnimationIndex(((Widget *)(scene + 0xbc88))[i].image, i + 130);
  for (int i = 0; i < frames; i++)
    SetSpriteAnimationIndex(((Widget *)(scene + 0xbc88))[i].image,
                    i + (i == 0 ? 126 : 122));
  SetSpriteAnimationIndex(scene + 0xba70, style + 78);
  for (int i = 0; i < 4; i++)
    SetControlVisibility(scene + 0xb088 + i * 216, 0);
  for (int i = 0; i < frames; i++)
    SetControlVisibility(scene + 0xb088 + i * 216, i == 0);
}
