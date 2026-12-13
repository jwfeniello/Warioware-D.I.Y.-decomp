#ifndef OV023_SCENE_LAYERS_H
#define OV023_SCENE_LAYERS_H
typedef unsigned char u8;
struct Step {
  int end, primary, secondary;
};
struct Display {
  u8 pad[16];
  unsigned primary;
  u8 p2[0x124];
  unsigned secondary;
};
struct Pair {
  int tiles, image;
};
extern "C" {
extern Display target_020c94f4;
extern Pair target_021eec6c[], target_021eea04[];
extern int target_021efb2c[], target_021eff90[];
extern u8 target_021a0a6c[], target_021a0ae4[], target_021a0af8[],
    target_021a0b34[], target_021a0b48[];
int target_02007eb0(int);
void target_02007b0c(u8 *, int, int), target_02008a28(int, int, int, int),
    target_02008fac(u8 *, int, u8 *);
}
#endif
