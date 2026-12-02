typedef unsigned char u8;
extern "C" {
extern u8 *target_021f04b8[];
extern u8 target_021a0a6c[], target_021f18a0[];
void target_02005b84(u8 *, int);
void target_02005ba4(u8 *, int);
void target_02005bb0(u8 *, int);
void target_02007b0c(u8 *, u8 *, int);
int target_02007eb0(int);
void target_0200aa2c(u8 *, int);
void target_0200d75c(u8 *, unsigned short, int, int, int, int);
void target_0200d78c(u8 *, unsigned short, int, int, int, int, int);
void target_0200d814(u8 *);
void target_0200ea20(u8 *, int);
void target_02010eb0(u8 *, u8 *);
void target_021e42ec(u8 *, u8 *);
}
extern "C" void ov024_021ee584_usa_SetSceneMotionTracks(u8 *scene) {
  *(short *)(scene + 0x434ac) = 0;
  *(short *)(scene + 0x434ae) = 0;
  target_0200d814(scene + 0x434bc);
  target_0200d75c(scene + 0x434bc, 0, -1, -32, -32, 0);
  target_0200d78c(scene + 0x434bc, 68, 5, 128, 284, 1, 1);
  target_0200d75c(scene + 0x434bc, 121, 5, 128, 118, 1);
  target_0200d75c(scene + 0x434bc, 129, 5, 128, 94, 1);
  target_0200d75c(scene + 0x434bc, 136, 5, 128, 70, 1);
  target_0200d75c(scene + 0x434bc, 144, 5, 128, 46, 1);
  target_0200d75c(scene + 0x434bc, 151, 5, 128, 22, 1);
  target_0200d75c(scene + 0x434bc, 159, 5, 128, -2, 1);
  target_0200d75c(scene + 0x434bc, 166, 5, 128, -26, 1);
  target_0200d75c(scene + 0x434bc, 174, 5, 128, -50, 1);
  target_0200d75c(scene + 0x434bc, 181, 5, 128, -74, 1);
  target_0200d75c(scene + 0x434bc, 189, 5, 128, -98, 1);
  target_0200d75c(scene + 0x434bc, 196, 5, 128, -122, 1);
  target_0200d75c(scene + 0x434bc, 206, 5, 128, -136, 1);
  target_0200d75c(scene + 0x434bc, 216, 6, 128, -136, 1);
  target_0200d75c(scene + 0x434bc, 226, 7, 128, -136, 1);
  scene[0x434c4] = (scene[0x434c4] & ~2);
  target_0200ea20(scene + 0x43498, 1);
  *(short *)(scene + 0x4333c) = 0;
  *(short *)(scene + 0x4333e) = 0;
  target_0200d814(scene + 0x4334c);
  target_0200d75c(scene + 0x4334c, 0, -1, -32, -32, 0);
  target_0200d75c(scene + 0x4334c, 68, 5, 128, 512, 1);
  target_0200d75c(scene + 0x4334c, 121, 5, 128, 374, 1);
  target_0200d75c(scene + 0x4334c, 129, 5, 128, 350, 1);
  target_0200d75c(scene + 0x4334c, 136, 5, 128, 326, 1);
  target_0200d75c(scene + 0x4334c, 144, 5, 128, 302, 1);
  target_0200d75c(scene + 0x4334c, 151, 5, 128, 278, 1);
  target_0200d75c(scene + 0x4334c, 159, 5, 128, 254, 1);
  target_0200d75c(scene + 0x4334c, 166, 5, 128, 230, 1);
  target_0200d75c(scene + 0x4334c, 174, 5, 128, 206, 1);
  target_0200d75c(scene + 0x4334c, 181, 5, 128, 182, 1);
  target_0200d75c(scene + 0x4334c, 189, 5, 128, 158, 1);
  target_0200d75c(scene + 0x4334c, 196, 5, 128, 134, 1);
  target_0200d75c(scene + 0x4334c, 206, 5, 128, 120, 1);
  target_0200d75c(scene + 0x4334c, 216, 6, 128, 120, 1);
  target_0200d75c(scene + 0x4334c, 226, 7, 128, 120, 1);
  scene[0x43354] = (scene[0x43354] & ~2);
  target_0200ea20(scene + 0x43328, 1);
  target_0200aa2c(scene + 0x436d0, 12);
  *(short *)(scene + 0x43774) = 40;
  *(short *)(scene + 0x4361c) = 42;
  *(short *)(scene + 0x4361e) = 22;
  target_0200ea20(scene + 0x43608, 1);
  for (int i = 0; i < 2; ++i) {
    target_02010eb0(scene + 0x262c, scene + 0x43328 + i * 368);
  }
  target_02010eb0(scene + 0x262c, scene + 0x43608);
  target_02005bb0(scene + 0x411c8, 16);
  target_02005b84(scene + 0x411c8, 506);
  target_02007b0c(target_021a0a6c + 12 * target_02007eb0(20), target_021f18a0,
                  0);
  target_02007b0c(target_021a0a6c + 12 * target_02007eb0(36), target_021f18a0,
                  0);
  target_02007b0c(target_021a0a6c + 12 * target_02007eb0(24),
                  target_021f04b8[*(int *)(scene + 0x4475c)], 0);
  target_02007b0c(target_021a0a6c + 12 * target_02007eb0(40),
                  target_021f04b8[*(int *)(scene + 0x4475c)], 0);
  *(int *)(scene + 0x4475c) = 0;
  *(int *)(scene + 0x44748) = 0;
  *(int *)(scene + 0x4474c) = 0;
  *(int *)(scene + 0x44750) = 0;
  target_02005ba4(scene + 0x462fc, 581);
  target_021e42ec(scene, scene + 0x462fc);
}
