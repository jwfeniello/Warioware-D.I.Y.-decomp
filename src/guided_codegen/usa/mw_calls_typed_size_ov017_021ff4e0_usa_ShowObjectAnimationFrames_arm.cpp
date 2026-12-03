typedef unsigned char u8;
extern "C" {
extern u8 target_021cad24[];
extern int target_021a2ba4, target_021a2c64, target_021a2ba0;
int target_02030964(u8 *, int), target_02031458(u8 *, int, int),
    target_02031408(u8 *, int), target_02031200(u8 *, int, int);
unsigned short target_0203135c(u8 *);
void target_02011960(u8 *, int, int), target_0200ea20(u8 *, int),
    target_0200ef78(u8 *, u8 *);
}
struct Flag {
  u8 low : 7, disabled : 1;
};
struct Widget {
  u8 pad[200], image[168];
};
extern "C" {
int target_020310a4(u8 *, int, int);
extern short target_022010ac[];
void target_0200aa2c(u8 *, short), target_0200e560(u8 *, short, short);
}

extern "C" void ov017_021ff4e0_usa_ShowObjectAnimationFrames(u8 *scene,
                                                             int style) {
  u8 **owner = (u8 **)(target_021cad24 + 0xb2c);
  int frames = target_02031458(*owner, *(int *)(scene + 0xfbd4),
                               *(int *)(scene + 0xfbd0));
  scene[0xfbc8] = frames >= 2;
  target_0200ea20(scene + 0xafb0, frames != 0);
  *(int *)(scene + 0xafbc) = -32768;
  target_0200e560(scene + 0xafb0, 104, 94);
  {
    short style = ((short *)target_022010ac)[(target_020310a4(
        *owner, *(int *)(scene + 0xfbd4), *(int *)(scene + 0xfbd0)))];
    target_0200aa2c(scene + 0xc310, style);
  }
  for (int i = 0; i < 4; i++)
    target_0200aa2c(((Widget *)(scene + 0xbc88))[i].image, i + 130);
  for (int i = 0; i < frames; i++)
    target_0200aa2c(((Widget *)(scene + 0xbc88))[i].image,
                    i + (i == 0 ? 126 : 122));
  target_0200aa2c(scene + 0xba70, style + 78);
  for (int i = 0; i < 4; i++)
    target_0200ea20(scene + 0xb088 + i * 216, 0);
  for (int i = 0; i < frames; i++)
    target_0200ea20(scene + 0xb088 + i * 216, i == 0);
}
