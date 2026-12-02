typedef unsigned char u8;
extern "C" {
extern int target_021a2c64, target_021a2ba4, target_021cb850;
int target_02030964(int, int), target_02030f94(int, int);
void target_020375f0(u8 *, int), target_0200ea20(u8 *, int);
}
extern "C" void ov017_021fe008_usa_UpdateSecondaryControlPair(u8 *editor) {
  int *ctx = &target_021cb850;
  if (target_02030964(*ctx, (*(int *)&target_021a2ba4))) {
    target_020375f0(editor + 40280,
                    target_02030f94(*ctx, (*(int *)&target_021a2ba4)));
    target_0200ea20(editor + 39912, 1);
    target_0200ea20(editor + 40280, 1);
  } else {
    target_0200ea20(editor + 39912, 0);
    target_0200ea20(editor + 40280, 0);
  }
}
