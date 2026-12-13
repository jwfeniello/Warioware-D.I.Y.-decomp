#ifndef OV026_SCENE_ANIMATION_H
#define OV026_SCENE_ANIMATION_H
typedef unsigned char u8;
struct FrameStep {
  int frame, duration;
};
struct SceneSprite {
  u8 prefix[0xc8], animation[0xa8];
};
extern "C" {
void target_021ec804(u8 *scene), target_021ec000(u8 *scene, int frame),
    target_021ec6f0(u8 *scene, int variant), target_021ec780(u8 *scene),
    target_0200aa6c(u8 *animation, short frame),
    target_0200aa2c(u8 *animation, short frame),
    target_0200ea20(u8 *sprite, int visible);
int target_021ebc74(u8 *scene, int frame, FrameStep *steps, int count,
                    int repeat);
}
#endif
