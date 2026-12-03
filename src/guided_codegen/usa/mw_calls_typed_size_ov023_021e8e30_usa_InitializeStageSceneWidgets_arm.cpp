typedef unsigned char u8;
struct Widget {
  u8 padding[20];
  short x, y;
  u8 middle[176], image[52];
  int speed;
  u8 tail[112];
};
struct Motion {
  int x, y, dx, dy;
};
extern "C" {
extern int target_021a2c44, target_020c0b70;
extern u8 target_020c94f4[], target_021ee920[], target_021ee5e8[];
void target_0200ea20(void *, int), target_0200aa2c(void *, short),
    target_0200aa6c(void *, int), target_021e920c(Widget *, short, short),
    target_02005bb0(u8 *, int), target_02005b84(u8 *, int),
    target_021e41c4(u8 *), target_021ed7c4(u8 *, int, u8 *, int),
    target_021ed69c(u8 *, int, u8 *, int), target_02005ba4(u8 *, int),
    target_021e42ec(u8 *, u8 *);
}
extern "C" {
extern int target_021ee0a4[], target_021ee08c[], target_021ee098[];
}
extern "C" {
extern u8 target_021ee330[], target_021ee3b4[];
void target_0200d814(void *),
    target_0200d75c(void *, unsigned short, int, int, int, int);
int target_020b3f68(int, int);
}
extern "C" {
extern u8 target_021f03f4[], target_021a0af8[], target_021eeb1c[],
    target_021ee264[], target_021a0a6c[], target_021f0420[], target_021a0b70[],
    target_021f0430[];
void target_0200136c(void *), target_02008ddc(void *, int, int),
    target_021edba4(void *, int, void *, int),
    target_021ed9a8(void *, int, void *, int),
    target_02007a58(void *, void *, int),
    target_0200b0d8(void *, int, void *, int, int),
    target_020118bc(void *, int, int, int), target_02010eb0(void *, void *);
int target_02007eb0(int);
}

extern "C" void ov023_021e8e30_usa_InitializeStageSceneWidgets(u8 *s) {
  target_0200136c(target_021f03f4);
  (*(int *)(target_020c94f4 + 0x30)) = 7;
  (*(int *)(target_020c94f4 + 0x158)) = 7;
  (*(int *)(target_020c94f4 + 0x48)) = 6;
  (*(int *)(target_020c94f4 + 0x170)) = 6;
  (*(int *)(target_020c94f4 + 0x10)) = 0x17;
  (*(int *)(target_020c94f4 + 0x138)) = 0x17;
  (*(int *)(target_020c94f4 + 0x64)) = 0;
  (*(int *)(target_020c94f4 + 0x68)) = 0;
  (*(int *)(target_020c94f4 + 0x6C)) = 1;
  (*(int *)(target_020c94f4 + 0x18C)) = 0;
  (*(int *)(target_020c94f4 + 0x190)) = 0;
  (*(int *)(target_020c94f4 + 0x194)) = 1;
  (*(int *)(target_020c94f4 + 0x34)) = 1;
  target_02008ddc(target_021a0af8, 3, 0);
  target_021edba4(s, 0, target_021eeb1c, 0x1C);
  target_021ed9a8(s, 0, target_021ee264, 8);
  target_02007a58((0xC * target_02007eb0(0x18)) + target_021a0a6c,
                  target_021f0420, 0);
  target_02007a58((0xC * target_02007eb0(0x28)) + target_021a0a6c,
                  target_021f0420, 0);
  target_0200b0d8(target_021a0b70, 0x10, target_021f0430, 0, 1U);
  target_0200b0d8(target_021a0b70, 0x20, target_021f0430, 0, 1U);
  target_020118bc(s + 0x45050, (*(int *)(s + 0x422F4)), (*(int *)(s + 0x422F8)),
                  0);
  (*(short *)(s + 0x451BC)) = 0x18;
  target_0200aa2c(s + 0x45118, 1);
  (*(short *)(s + 0x45064)) = 0x80;
  (*(short *)(s + 0x45066)) = 0x51;
  target_0200ea20(s + 0x45050, 1);
  target_020118bc(s + 0x451C0, (*(int *)(s + 0x422F4)), (*(int *)(s + 0x422F8)),
                  0);
  (*(short *)(s + 0x4532C)) = 0x18;
  target_0200aa2c(s + 0x45288, 0);
  target_0200ea20(s + 0x451C0, 0);
  target_020118bc(s + 0x45330, (*(int *)(s + 0x422F4)), (*(int *)(s + 0x422F8)),
                  0);
  (*(short *)(s + 0x4549C)) = 0x28;
  target_0200aa2c(s + 0x453F8, 0);
  target_0200ea20(s + 0x45330, 0);
  target_020118bc(s + 0x454A0, (*(int *)(s + 0x422F4)), (*(int *)(s + 0x422F8)),
                  0);
  (*(short *)(s + 0x4560C)) = 0x18;
  target_0200aa2c(s + 0x45568, 0);
  target_0200ea20(s + 0x454A0, 0);
  target_020118bc(s + 0x45610, (*(int *)(s + 0x422F4)), (*(int *)(s + 0x422F8)),
                  0);
  (*(short *)(s + 0x4577C)) = 0x18;
  target_0200aa2c(s + 0x456D8, 0);
  target_0200ea20(s + 0x45610, 0);
  target_020118bc(s + 0x44E94, (*(int *)(s + 0x42304)), (*(int *)(s + 0x42308)),
                  0);
  (*(short *)(s + 0x45000)) = 0x18;
  (*(short *)(s + 0x44EA8)) = 0xB1;
  (*(short *)(s + 0x44EAA)) = 0x89;
  target_0200aa2c(s + 0x44F5C, 0xA);
  target_0200ea20(s + 0x44E94, 0);
  target_02010eb0(s + 0x2704, s + 0x45050);
  target_02010eb0(s + 0x2704, s + 0x451c0);
  target_02010eb0(s + 0x2704, s + 0x45330);
  target_02010eb0(s + 0x2704, s + 0x454a0);
  target_02010eb0(s + 0x2704, s + 0x45610);
  target_02010eb0(s + 0x2704, s + 0x44e94);
  (*(int *)(s + 0x45780)) = 0;
  (*(u8 *)(s + 0x4501C)) = 0;
  target_02005b84((s + 0x411C8), 0x1E0);
  target_02005ba4(s + 0x46060, 290);
}
