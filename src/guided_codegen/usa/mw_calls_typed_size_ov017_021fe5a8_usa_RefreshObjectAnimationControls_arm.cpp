/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshObjectAnimationControls ov017_021fe5a8_usa_RefreshObjectAnimationControls
#define SetEntryAnimation target_02011960
#define CountObjectAnimations target_02031408
#define GetFreeObjectTileCount target_0203135c
#define GetObjectFrameTileCount target_0203127c
#define GetObjectAnimationByte16 target_02031458
#define IsGlobalMode2Or4_021ff77c target_021ff77c
#define ObjectRulesReferenceValue target_02030b3c
#define GetObjectAnimationCapacity target_02031200
#define SetControlVisibility target_0200ea20
#define SetObjectAnimationControlsVisibility_021ff690 target_021ff690
/* NAMES END */
typedef unsigned char u8;
struct ControlFlags {
  u8 active : 1;
};
extern "C" {
extern u8 *target_021cb850;
extern int target_021a2ba4;
int GetObjectAnimationByte16(u8 *, int, int), CountObjectAnimations(u8 *, int),
    IsGlobalMode2Or4_021ff77c(u8 *), ObjectRulesReferenceValue(u8 *, int, int);
unsigned GetObjectAnimationCapacity(u8 *, int, int), GetFreeObjectTileCount(u8 *),
    GetObjectFrameTileCount(u8 *, int);
void SetEntryAnimation(u8 *, int, int), SetControlVisibility(u8 *, int),
    SetObjectAnimationControlsVisibility_021ff690(u8 *);
}

extern "C" void RefreshObjectAnimationControls(u8 *s) {
  u8 **const game = &target_021cb850;
  ((ControlFlags *)(s + 10108))->active = 1;
  ((ControlFlags *)(s + 12684))->active = 0;
  ((ControlFlags *)(s + 13052))->active = 0;
  ((ControlFlags *)(s + 13420))->active = 0;
  if (GetObjectAnimationByte16(*game, target_021a2ba4, *(int *)(s + 0xfbd0))) {
    ((ControlFlags *)(s + 10476))->active = 1;
    ((ControlFlags *)(s + 10844))->active = 0;
    ((ControlFlags *)(s + 11212))->active = 1;
    ((ControlFlags *)(s + 11580))->active =
        CountObjectAnimations(*game, target_021a2ba4) >= 2;
    ((ControlFlags *)(s + 11948))->active = 1;
    ((ControlFlags *)(s + 12316))->active =
        CountObjectAnimations(*game, target_021a2ba4) == 1;
    SetEntryAnimation(s + 0x2ff0, 0,
                    CountObjectAnimations(*game, target_021a2ba4) == 1 ? 0 : 2);
    int enabled = CountObjectAnimations(*game, target_021a2ba4) != 4;
    if (enabled)
      enabled = !IsGlobalMode2Or4_021ff77c(s);
    SetControlVisibility(s + 0x2ba0, enabled);
    {
      u8 *data = *game;
      unsigned cost =
          GetObjectAnimationCapacity(data, target_021a2ba4, *(int *)(s + 0xfbd0));
      int available = cost <= GetFreeObjectTileCount(data);
      SetEntryAnimation(s + 11168, 0, available ? 0 : 2);
    }
    SetEntryAnimation(
        s + 0x2d10, 0,
        ObjectRulesReferenceValue(*game, target_021a2ba4, *(int *)(s + 0xfbd0)) ? 2 : 0);
  } else {
    ((ControlFlags *)(s + 10476))->active = 0;
    ((ControlFlags *)(s + 10844))->active = 1;
    ((ControlFlags *)(s + 11212))->active = 0;
    ((ControlFlags *)(s + 11580))->active = 0;
    ((ControlFlags *)(s + 11948))->active = 0;
    ((ControlFlags *)(s + 12316))->active = 1;
    {
      u8 *data = *game;
      unsigned cost = GetObjectFrameTileCount(data, target_021a2ba4);
      int available = cost <= GetFreeObjectTileCount(data);
      SetEntryAnimation(s + 10800, 0, available ? 0 : 2);
    }
    {
      u8 *data = *game;
      unsigned cost = GetObjectFrameTileCount(data, target_021a2ba4);
      int available = cost <= GetFreeObjectTileCount(data);
      SetEntryAnimation(s + 12272, 0, available ? 0 : 2);
    }
  }
  SetObjectAnimationControlsVisibility_021ff690(s);
}
