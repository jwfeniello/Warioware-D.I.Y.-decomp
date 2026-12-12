/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSecondaryControlPair ov017_021fe008_usa_UpdateSecondaryControlPair
#define SetControlVisibility target_0200ea20
#define IsObjectSlotUsed target_02030964
#define ClearObjectNameEntry target_02030f94
#define DrawSpriteText_020375f0 target_020375f0
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern int target_021a2c64, target_021a2ba4, target_021cb850;
int IsObjectSlotUsed(int, int), ClearObjectNameEntry(int, int);
void DrawSpriteText_020375f0(u8 *, int), SetControlVisibility(u8 *, int);
}
extern "C" void UpdateSecondaryControlPair(u8 *editor) {
  int *ctx = &target_021cb850;
  if (IsObjectSlotUsed(*ctx, (*(int *)&target_021a2ba4))) {
    DrawSpriteText_020375f0(editor + 40280,
                    ClearObjectNameEntry(*ctx, (*(int *)&target_021a2ba4)));
    SetControlVisibility(editor + 39912, 1);
    SetControlVisibility(editor + 40280, 1);
  } else {
    SetControlVisibility(editor + 39912, 0);
    SetControlVisibility(editor + 40280, 0);
  }
}
