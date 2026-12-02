struct Sprite {
  unsigned char data[0x170];
};
typedef unsigned char u8;
struct Resource {
  int data[3];
};
extern "C" {
extern Resource target_021a0a6c[];
extern u8 target_021edac8[], target_021eda88[], target_021ed7f0[],
    target_021ed8d4[];
int target_02039dbc(u8 *), target_02007eb0(int);
void target_02007a58(Resource *, u8 *, int),
    target_02007b0c(Resource *, u8 *, int), target_0200136c(u8 *),
    target_021ebe70(u8 *), target_02005b84(u8 *, int),
    target_020118bc(u8 *, int, int, int), target_0200aa2c(u8 *, int),
    target_0200ea20(u8 *, int), target_02010eb0(u8 *, u8 *),
    target_02005bb0(u8 *, int);
}
extern "C" void ov022_021eae48_usa_InitSceneSprites(u8 *state) {
  target_02007b0c(&target_021a0a6c[target_02007eb0(20)], target_021ed7f0, 0);
  target_02007b0c(&target_021a0a6c[target_02007eb0(36)], target_021ed7f0, 0);
  target_02007b0c(&target_021a0a6c[target_02007eb0(24)], target_021ed8d4, 0);
  target_02007b0c(&target_021a0a6c[target_02007eb0(40)], target_021ed8d4, 0);
  for (int i = 0; i < 4; i++) {
    target_020118bc(((u8 *)&((Sprite *)(state + 0x43184))[i]),
                    *(int *)(state + 0x42304), *(int *)(state + 0x42308), 0);
    *(short *)(((u8 *)&((Sprite *)state)[i]) + 0x432f0) = 40;
    target_0200aa2c(((u8 *)&((Sprite *)(state + 0x43184))[i]) + 0xc8, 0);
    target_0200ea20(((u8 *)&((Sprite *)(state + 0x43184))[i]), 0);
  }
  for (int i = 0; i < 4; i++)
    target_02010eb0(state + 0x262c, state + 0x43184 + i * 0x170);
  target_02005bb0(state + 0x411c8, 16);
  target_02005b84(state + 0x411c8, 0x180);
}
