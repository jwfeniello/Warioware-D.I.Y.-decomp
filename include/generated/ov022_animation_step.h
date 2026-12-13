#ifndef OV022_ANIMATION_STEP_H
#define OV022_ANIMATION_STEP_H

typedef unsigned char u8;

struct AnimationStep {
  int end;
  int layer;
  int frame;
};

extern "C" {
void target_021eb180(u8 *scene, int layer);
void target_021eb1f8(u8 *scene, int frame, int animate, int all);
}

#endif
