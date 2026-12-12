/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateObjectCapacityIndicator ov012_021e9488_usa_UpdateObjectCapacityIndicator
#define GetFreeObjectTileCount target_0203135c
#define GetObjectTotalCapacity target_02031188
#define CountObjectAnimations target_02031408
#define SetEntryAnimation target_02011960
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 target_021b5d24[], target_021a5d24[];
int GetFreeObjectTileCount(u8 *), GetObjectTotalCapacity(u8 *, int),
    CountObjectAnimations(u8 *, int);
void SetEntryAnimation(u8 *, int, int);
}

extern "C" void UpdateObjectCapacityIndicator(u8 *scene) {
  int capacity = GetFreeObjectTileCount(target_021b5d24);
  u8 *const objectBank = target_021a5d24;
  int size = GetObjectTotalCapacity(objectBank, scene[0x5ec8]);
  int flag = CountObjectAnimations(objectBank, scene[0x5ec8]);
  int state = (flag != 1 || capacity >= size) ? 0 : 2;
  SetEntryAnimation(scene + 0x60ec, 0, state);
}
