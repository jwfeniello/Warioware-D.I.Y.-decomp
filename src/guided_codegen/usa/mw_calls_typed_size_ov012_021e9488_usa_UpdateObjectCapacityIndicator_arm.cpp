typedef unsigned char u8;
extern "C" {
extern u8 target_021b5d24[], target_021a5d24[];
int target_0203135c(u8 *), target_02031188(u8 *, int),
    target_02031408(u8 *, int);
void target_02011960(u8 *, int, int);
}

extern "C" void ov012_021e9488_usa_UpdateObjectCapacityIndicator(u8 *scene) {
  int capacity = target_0203135c(target_021b5d24);
  u8 *const objectBank = target_021a5d24;
  int size = target_02031188(objectBank, scene[0x5ec8]);
  int flag = target_02031408(objectBank, scene[0x5ec8]);
  int state = (flag != 1 || capacity >= size) ? 0 : 2;
  target_02011960(scene + 0x60ec, 0, state);
}
