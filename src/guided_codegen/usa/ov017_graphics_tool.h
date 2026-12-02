#ifndef OV017_GRAPHICS_TOOL_H
#define OV017_GRAPHICS_TOOL_H
typedef unsigned char u8;
#include "src/guided_codegen/usa/member_callback.h"
struct AudioContext {
  u8 *data;
};
extern "C" {
extern AudioContext target_0219f040;
extern MemberCallbackRecord target_02202600[];
int target_021f4ea4(u8 *), target_021f5f7c(u8 *);
void target_0208dd2c(u8 *, int), target_0208dea0(int, u8 *),
    target_02037bd4(u8 *, u8 *, int, int, int), target_021f1dd4(u8 *),
    target_021f1a80(u8 *), target_02037cf8(u8 *, u8 *, int, int);
}
#endif
