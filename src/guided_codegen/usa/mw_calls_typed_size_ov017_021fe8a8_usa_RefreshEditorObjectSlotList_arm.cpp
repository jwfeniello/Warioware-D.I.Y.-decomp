/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshEditorObjectSlotList ov017_021fe8a8_usa_RefreshEditorObjectSlotList
#define SetEntryAnimation target_02011960
#define SetControlVisibility target_0200ea20
#define IsObjectSlotUsed target_02030964
#define MoveControlToControl target_0200ef78
#define GetObjectAnimationByte16 target_02031458
#define CountObjectAnimations target_02031408
#define GetObjectAnimationCapacity target_02031200
#define GetFreeObjectTileCount target_0203135c
#define GetObjectAnimationByte15 target_020310a4
#define SetSpriteAnimationIndex target_0200aa2c
#define SetWidgetPosition target_0200e560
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

extern "C" void RefreshEditorObjectSlotList(u8 *scene) {
  SetControlVisibility(scene + 0x7dd0, 0);
  for (int i = 0; i < 15; i++) {
    u8 *widget = scene + 0x6840 + i * 368;
    if (IsObjectSlotUsed(*(u8 **)(target_021cad24 + 0xb2c), i)) {
      if (target_021a2ba4 == i) {
        MoveControlToControl(scene + 0x7dd0, widget);
        SetControlVisibility(scene + 0x7dd0, 1);
      }
      SetEntryAnimation(widget, 0, 0);
      ((Flag *)(widget + 32))->disabled = (target_021a2c64 == i);
    } else {
      SetEntryAnimation(widget, 1, 0);
      widget[32] |= 128;
    }
  }
}
