/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshAnimationFrameControls ov019_021f9654_usa_RefreshAnimationFrameControls
#define SetEntryAnimation target_02011960
#define SetControlVisibility target_0200ea20
#define SetObjectAnimationPreviewParams target_02032f98
#define UpdateFrameSelectionControls target_021fb548
#define GetObjectAnimationByte16 target_02031458
/* NAMES END */
typedef unsigned char u8;
struct Point {
  int x, y;
};
extern "C" {
extern u8 *target_021cb850;
void SetControlVisibility(u8 *, int), SetObjectAnimationPreviewParams(u8 *, u8 *, int, int, int),
    SetEntryAnimation(u8 *, int, int), UpdateFrameSelectionControls(u8 *);
int GetObjectAnimationByte16(u8 *, int, int);
}

extern "C" {
extern u8 target_021cad24[], target_021a2d24[];
}
struct Storage {
  u8 pad[0xb2c];
  u8 *record;
};

extern "C" void RefreshAnimationFrameControls(u8 *s) {
  SetControlVisibility(s + 0x10ed0, 1);
  SetObjectAnimationPreviewParams(s + 0x10ed0, (*(u8 **)(target_021a2d24 + 0x28b2c)),
                  *(int *)(s + 0x2b768), *(int *)(s + 0x2b818), 0);
  *(int *)(s + 0x10fc0) = *(int *)(s + 0x2b7f8);
  *(int *)(s + 0x10fc4) = *(int *)(s + 0x2b7fc);
  int n = GetObjectAnimationByte16((*(u8 **)(target_021a2d24 + 0x28b2c)),
                          *(int *)(s + 0x2b768), *(int *)(s + 0x2b818));
  for (int i = 0; i < 4; ++i)
    SetEntryAnimation(s + 0xff00 + (i + 6) * 368, 0, i < n ? 0 : 8);
  SetEntryAnimation(s + 0x107a0, 0, 4);
  UpdateFrameSelectionControls(s);
}
