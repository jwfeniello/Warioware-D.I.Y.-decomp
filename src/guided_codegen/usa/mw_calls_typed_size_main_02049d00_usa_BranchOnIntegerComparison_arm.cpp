#include "src/guided_codegen/usa/script_command.h"
extern "C" {
void target_0204d3b4(u8 *, signed char *, const u8 *);
}

extern "C" int main_02049d00_usa_BranchOnIntegerComparison(u8 *script) {
  u8 *command = (u8 *)&target_021cc998;
  int lhs = 0;
  int rhs = 0;
  signed char op = 0;
  u8 label = 0;
  u8 expected = 1;
  target_0204ce94(script, &lhs, command + 4);
  target_0204d3b4(script, &op, command + 12);
  target_0204ce94(script, &rhs, command + 20);
  target_0204c52c(script, &expected, command + 28);
  target_0204c6d4(script, &label, command + 36);
  bool result;
  switch (op) {
  case '=':
    result = lhs == rhs;
    break;
  case '!':
    result = lhs != rhs;
    break;
  case '<':
    result = lhs < rhs;
    break;
  case '>':
    result = lhs > rhs;
    break;
  default:
    result = !expected;
    break;
  }
  if (result == expected && label != 255) {
    target_02034f04(target_021cc990, label, 0);
    return 0;
  }
  return 1;
}
