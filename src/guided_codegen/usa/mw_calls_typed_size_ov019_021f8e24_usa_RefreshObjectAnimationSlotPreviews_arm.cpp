/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshObjectAnimationSlotPreviews ov019_021f8e24_usa_RefreshObjectAnimationSlotPreviews
#define SetFlagAndRefresh_0200d480 target_0200d480
#define HasObjectAnimationFrames target_0203099c
#define SetEntryAnimation target_02011960
#define SetObjectAnimationPreviewParams target_02032f98
#define MoveControlToControl target_0200ef78
#define SetControlVisibility target_0200ea20
#define DrawAnimationSlotObjectName target_021f1740
#define DrawObjectAnimationName target_021f1790
#define ConstructImageBuffer target_01ff81c4
#define InitCanvasSurface target_01ff82f0
#define FillBufferRange target_01ff8398
#define DrawObjectSlotPreview target_021f1960
#define DestructImageBuffer target_01ff81fc
/* NAMES END */
typedef unsigned char u8;
struct Widget {
  u8 bytes[368];
};
extern "C" {
extern u8 *target_021cb850, target_021cad24[];
int HasObjectAnimationFrames(u8 *, int, int);
void SetObjectAnimationPreviewParams(u8 *, u8 *, int, int, int), SetFlagAndRefresh_0200d480(u8 *),
    MoveControlToControl(u8 *, u8 *), SetControlVisibility(u8 *, int),
    DrawAnimationSlotObjectName(u8 *), DrawObjectAnimationName(u8 *, int, int),
    SetEntryAnimation(u8 *, int, int), ConstructImageBuffer(int *),
    InitCanvasSurface(int *, int, int), FillBufferRange(int *, int),
    DrawObjectSlotPreview(u8 *, int *, int, int, u8 *), DestructImageBuffer(int *);
}

extern "C" void RefreshObjectAnimationSlotPreviews(u8 *s) {
  for (int i = 0; i < 4; ++i) {
    u8 **save = &target_021cb850;
    if (HasObjectAnimationFrames(*save, *(int *)(s + 0x2b814), i)) {
      SetObjectAnimationPreviewParams(s + 0xeae8, *save, *(int *)(s + 0x2b814), i, 0);
      *(int *)(s + 0xebdc) = -1;
      *(int *)(s + 0xebd8) = 1;
      *(int *)(s + 0xebe0) = 0;
      s[0xebd4] = 0;
      break;
    }
  }
  SetFlagAndRefresh_0200d480(s + 0xdb3c);
  SetFlagAndRefresh_0200d480(s + 0xdcac);
  MoveControlToControl(
      s + 0xe698,
      ((Widget *)(s + 0xd9a8))[5 + *(unsigned *)(s + 0xebcc)].bytes);
  SetFlagAndRefresh_0200d480(s + 0xe82c);
  SetControlVisibility(s + 0xe808, 0);
  DrawAnimationSlotObjectName(s);
  DrawObjectAnimationName(s, *(int *)(s + 0x2b814), *(int *)(s + 0xebcc));
  for (int i = 0; i < 4; ++i) {
    u8 *w = ((Widget *)(s + 0xd9a8))[i + 5].bytes;
    SetEntryAnimation(w, 0, 0);
    if (HasObjectAnimationFrames(*(u8 **)(target_021cad24 + 0xb2c),
                        *(int *)(s + 0x2b814), i)) {
      SetEntryAnimation(w, 1, 0);
      int image[10];
      ConstructImageBuffer(image);
      InitCanvasSurface(image, 4, 4);
      FillBufferRange(image, 0);
      DrawObjectSlotPreview(s, image, *(int *)(s + 0x2b814), i, w);
      DestructImageBuffer(image);
    }
  }
}
