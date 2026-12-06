typedef unsigned char u8;
extern "C" {
extern struct { u8 pad[0xb2c]; u8 *p; } target_021cad24;
extern u8 target_0219f0e3, *target_021cb850, *target_021a2be8, *target_021a2c50, *target_021a2c4c;
extern int target_021a2ca8, target_021a2c94, target_021a2c68, target_021a2c64, target_021a2c24, target_021a2ba0, target_021a2bac, target_021a2c40, target_020c0b60;
void target_02002298(u8 *, int), target_0202ea58(u8 *), target_0202ea98(u8 *, int, int), target_021e2acc(u8 *, u8 *), target_0202ec8c(u8 *, int);
int target_02030964(u8 *, int);
unsigned short target_0203135c(u8 *);
}

extern "C" void ov012_021e6b84_usa_ChooseCreationMenuDestination(u8 *scene) {
  u8 *flag = &target_0219f0e3;
  *flag = 0;
  switch (*(short *)(scene + 0x296a)) {
  case 0:
    if (!target_021a2ca8) {
      target_02002298(*(u8 **)(scene + 16), 11);
      target_021a2c94 = 0;
      target_0202ea58(target_021cad24.p);
    } else {
      u8 **save = &target_021cb850;
      if (target_02030964(*save, target_021a2ca8 - 1) || target_0203135c(*save)) {
        target_02002298(*(u8 **)(scene + 16), 14);
        if (target_02030964(*save, target_021a2ca8 - 1)) {
          target_021a2c68 = 1;
        } else {
          target_0202ea98(*save, target_021a2ca8 - 1, 0);
          target_021a2c68 = 0;
        }
        target_021a2c64 = target_021a2ca8 - 1;
        target_021a2ba0 = -(target_021a2c24 == 1);
      }
    }
    break;
  case 1: {
    target_021e2acc(scene, 0);
    target_02002298(*(u8 **)(scene + 16), 12);
    u8 **save = (u8 **)((u8 *)&target_021cb850 + 0);
    target_0202ec8c(*save, 0);
    target_021a2be8 = *save;
    target_021a2c50 = *save + 0xb95a;
    target_021a2c4c = *save + 0xea6c;
    target_021a2bac = 0;
    target_021a2c40 = 0;
    target_020c0b60 = -1;
    break;
  }
  case 2:
    target_02002298(*(u8 **)(scene + 16), 13);
    break;
  }
  *flag = 0;
}
