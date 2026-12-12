/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateEditorControlPair ov017_021fdc98_usa_UpdateEditorControlPair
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
extern "C" void UpdateEditorControlPair(u8 *editor) {
  int *ctx = &target_021cb850;
  if (IsObjectSlotUsed(*ctx, (*(int *)&target_021a2c64))) {
    DrawSpriteText_020375f0(editor + 37640,
                    ClearObjectNameEntry(*ctx, (*(int *)&target_021a2c64)));
    SetControlVisibility(editor + 37272, 1);
    SetControlVisibility(editor + 37640, 1);
  } else {
    SetControlVisibility(editor + 37272, 0);
    SetControlVisibility(editor + 37640, 0);
  }
}
