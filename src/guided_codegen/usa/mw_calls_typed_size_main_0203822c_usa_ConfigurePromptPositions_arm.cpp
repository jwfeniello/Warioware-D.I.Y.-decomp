
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" void target_0203812c(u8 *, u8 *, Point, Point, Point, Point);
extern "C" void main_0203822c_usa_ConfigurePromptPositions(u8 *panel,
                                                           u8 *control, Point a,
                                                           Point b, Point c,
                                                           Point d) {
  target_0203812c(panel, control, a, b, c, d);
  panel[0x4a0] = 1;
}
