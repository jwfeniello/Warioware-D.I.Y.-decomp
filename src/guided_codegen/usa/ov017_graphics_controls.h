#ifndef OV017_GRAPHICS_CONTROLS_H
#define OV017_GRAPHICS_CONTROLS_H
typedef unsigned char u8;
#include "src/guided_codegen/usa/member_callback.h"
struct EditorState {
  u8 pad[0xb2c];
  int cursor;
};
extern "C" {
extern MemberCallbackRecord target_02205524[], target_020bfc00;
extern EditorState target_021cad24;
extern int target_021a2c64, target_021a2ba0, target_021a2ba4;
extern u8 target_020ca010[];
int target_021ff7f0(u8 *, int, int), target_0203127c(int, int);
void target_02037bd4(u8 *, u8 *, int, int, int),
    target_0200ee5c(u8 *, int, MemberCallbackRecord),
    target_0200f274(u8 *, int), target_02005be0(u8 *, int),
    target_021fb984(u8 *, int), target_0200e47c(u8 *), target_021fd548(u8 *),
    target_021fefa4(u8 *, int), target_0200ee2c(u8 *, int),
    target_0200f084(u8 *, int, int, int, int),
    target_02012198(u8 *, int, int, int, int), target_02005f8c(u8 *, int);
}
#endif
