typedef unsigned char u8;
extern "C" {
extern short target_020c0b5c, target_021a2b78;
extern int target_021a2bb4, target_021a2c30, target_020c0b68, target_021cb86c;
extern u8 target_021a2d24[], target_021b5d24[], target_021cad24[];
void target_0202b2c0(u8 *), target_0202b26c(u8 *, u8 *, int),
    target_0202be60(u8 *, u8 *, int, int, int), target_0203566c(u8 *),
    target_0202a4c8(u8 *, int, int, int), target_0202c25c(u8 *),
    target_021dee74(u8 *), target_021dfb9c(u8 *), target_0200e47c(u8 *);
unsigned target_0202a4d8(u8 *, int, int);
int target_0202da58(u8 *);
}
struct Save {
  u8 prefix[0x22680];
  u8 enabled[5];
};

extern "C" void ov015_021debd0_usa_InitializeCategoryScene(u8 *s) {
  int resume = 1;
  if (*(int *)(*(u8 **)(s + 16) + 116) != 28) {
    target_020c0b5c = 1;
    resume = 0;
    target_021a2b78 = 0;
    target_021a2bb4 = 0;
    target_021a2c30 = 0;
    target_020c0b68 = -1;
    target_0202b2c0(target_021a2d24);
    u8 *record = target_021b5d24;
    target_0202b26c(target_021a2d24, record, 0);
    if (!target_0202da58(record)) {
      target_0202be60(target_021a2d24, record, 0, 7,
                      *(int *)(target_021cad24 + 0xb48));
      for (int i = 0; i < 5; ++i)
        ((Save *)(target_021a2d24 + i))->enabled[0] = 1;
    }
  }
  target_0203566c(s);
  int *selected = &target_021cb86c;
  if (target_0202a4d8(target_021a2d24, 0, *selected) <= 1) {
    target_0202a4c8(target_021a2d24, 0, *selected, 2);
    target_0202c25c(target_021a2d24);
  }
  target_021dee74(s);
  if (resume) {
    target_021dfb9c(s);
    target_0200e47c(s + 0x133d4);
  }
}
