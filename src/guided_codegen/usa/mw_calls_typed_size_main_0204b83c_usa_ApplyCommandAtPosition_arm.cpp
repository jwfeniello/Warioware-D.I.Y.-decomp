#include "src/guided_codegen/usa/script_command.h"
extern "C" {
void target_0204c84c(u8 *, short *, const u8 *),
    target_0204d2f8(u8 *, signed char *, const u8 *),
    target_0200ea20(u8 *, int), target_0200fab4(u8 *, int, int);
}

extern "C" int main_0204b83c_usa_ApplyCommandAtPosition(u8 *script) {
  u8 *command = (u8 *)&target_021cc998;
  u8 mode = 0;
  short x = 0;
  short y = 0;
  signed char value = 0;
  target_0204c84c(script, &x, command + 4);
  target_0204c84c(script, &y, command + 12);
  target_0204c52c(script, &mode, command + 20);
  target_0204d2f8(script, &value, command + 28);
  target_0200ea20(script, 0);
  u8 *owner = *(u8 **)(script + 8);
  typedef u8 *(*Find)(u8 *, int, int);
  u8 *object = (*(Find **)owner)[15](owner, x, y);
  target_0200ea20(script, 1);
  if (object)
    target_0200fab4(object, mode, value);
  return 1;
}
