#include "src/guided_codegen/usa/script_command.h"

class HitRegion {
public:
  virtual void unknown0();
  virtual void unknown1();
  virtual void unknown2();
  virtual void unknown3();
  virtual void unknown4();
  virtual void unknown5();
  virtual void unknown6();
  virtual void unknown7();
  virtual void unknown8();
  virtual void unknown9();
  virtual int contains(short, short);
  u8 pad[12];
  short x, y;
};

extern "C" int main_0204a028_usa_BranchOnPointInSlot(u8 *script) {
  u8 *command = (u8 *)&target_021cc998;
  int slot = 0;
  int x = 0;
  int y = 0;
  u8 expected = 0;
  u8 label = 0;
  target_0204ce94(script, &slot, command + 4);
  target_0204ce94(script, &x, command + 12);
  target_0204ce94(script, &y, command + 20);
  target_0204c52c(script, &expected, command + 28);
  target_0204c6d4(script, &label, command + 36);
  // The cartridge checks both bounds with a conjunction here.
  if (slot < 0 && slot >= 5)
    return 0;
  if (label != 255) {
    u8 *object = *(u8 **)(script + slot * 8 + 0x128);
    bool hit = false;
    if (object) {
      HitRegion *region = (HitRegion *)object;
      if (region->contains((short)(x - region->x), (short)(y - region->y)))
        hit = true;
    }
    if (expected == hit) {
      target_02034f04(target_021cc990, label, 0);
      return 0;
    }
  }
  return 1;
}
