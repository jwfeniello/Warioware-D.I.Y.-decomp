/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSceneMotionTracks_021ee584 ov024_021ee584_usa_SetSceneMotionTracks
#define StartWidgetMotionDefault target_0200d75c
#define LoadPaletteFromBuffer target_02007b0c
#define GetSpriteShapeSizeIndex target_02007eb0
#define SetControlVisibility target_0200ea20
#define UpdateAnimationTimer target_0200d814
#define AttachChildToVector_02010eb0 target_02010eb0
#define ApplySpriteIfEnabled target_02005b84
#define PlaySoundEffect target_02005ba4
#define PlaySoundEffectAlt target_02005bb0
#define SetSpriteAnimationIndex target_0200aa2c
#define StartWidgetMotion target_0200d78c
#define SetTrackTempoAndPitch target_021e42ec
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 *target_021f04b8[];
extern u8 target_021a0a6c[], target_021f18a0[];
void ApplySpriteIfEnabled(u8 *, int);
void PlaySoundEffect(u8 *, int);
void PlaySoundEffectAlt(u8 *, int);
void LoadPaletteFromBuffer(u8 *, u8 *, int);
int GetSpriteShapeSizeIndex(int);
void SetSpriteAnimationIndex(u8 *, int);
void StartWidgetMotionDefault(u8 *, unsigned short, int, int, int, int);
void StartWidgetMotion(u8 *, unsigned short, int, int, int, int, int);
void UpdateAnimationTimer(u8 *);
void SetControlVisibility(u8 *, int);
void AttachChildToVector_02010eb0(u8 *, u8 *);
void SetTrackTempoAndPitch(u8 *, u8 *);
}
extern "C" void SetSceneMotionTracks_021ee584(u8 *scene) {
  *(short *)(scene + 0x434ac) = 0;
  *(short *)(scene + 0x434ae) = 0;
  UpdateAnimationTimer(scene + 0x434bc);
  StartWidgetMotionDefault(scene + 0x434bc, 0, -1, -32, -32, 0);
  StartWidgetMotion(scene + 0x434bc, 68, 5, 128, 284, 1, 1);
  StartWidgetMotionDefault(scene + 0x434bc, 121, 5, 128, 118, 1);
  StartWidgetMotionDefault(scene + 0x434bc, 129, 5, 128, 94, 1);
  StartWidgetMotionDefault(scene + 0x434bc, 136, 5, 128, 70, 1);
  StartWidgetMotionDefault(scene + 0x434bc, 144, 5, 128, 46, 1);
  StartWidgetMotionDefault(scene + 0x434bc, 151, 5, 128, 22, 1);
  StartWidgetMotionDefault(scene + 0x434bc, 159, 5, 128, -2, 1);
  StartWidgetMotionDefault(scene + 0x434bc, 166, 5, 128, -26, 1);
  StartWidgetMotionDefault(scene + 0x434bc, 174, 5, 128, -50, 1);
  StartWidgetMotionDefault(scene + 0x434bc, 181, 5, 128, -74, 1);
  StartWidgetMotionDefault(scene + 0x434bc, 189, 5, 128, -98, 1);
  StartWidgetMotionDefault(scene + 0x434bc, 196, 5, 128, -122, 1);
  StartWidgetMotionDefault(scene + 0x434bc, 206, 5, 128, -136, 1);
  StartWidgetMotionDefault(scene + 0x434bc, 216, 6, 128, -136, 1);
  StartWidgetMotionDefault(scene + 0x434bc, 226, 7, 128, -136, 1);
  scene[0x434c4] = (scene[0x434c4] & ~2);
  SetControlVisibility(scene + 0x43498, 1);
  *(short *)(scene + 0x4333c) = 0;
  *(short *)(scene + 0x4333e) = 0;
  UpdateAnimationTimer(scene + 0x4334c);
  StartWidgetMotionDefault(scene + 0x4334c, 0, -1, -32, -32, 0);
  StartWidgetMotionDefault(scene + 0x4334c, 68, 5, 128, 512, 1);
  StartWidgetMotionDefault(scene + 0x4334c, 121, 5, 128, 374, 1);
  StartWidgetMotionDefault(scene + 0x4334c, 129, 5, 128, 350, 1);
  StartWidgetMotionDefault(scene + 0x4334c, 136, 5, 128, 326, 1);
  StartWidgetMotionDefault(scene + 0x4334c, 144, 5, 128, 302, 1);
  StartWidgetMotionDefault(scene + 0x4334c, 151, 5, 128, 278, 1);
  StartWidgetMotionDefault(scene + 0x4334c, 159, 5, 128, 254, 1);
  StartWidgetMotionDefault(scene + 0x4334c, 166, 5, 128, 230, 1);
  StartWidgetMotionDefault(scene + 0x4334c, 174, 5, 128, 206, 1);
  StartWidgetMotionDefault(scene + 0x4334c, 181, 5, 128, 182, 1);
  StartWidgetMotionDefault(scene + 0x4334c, 189, 5, 128, 158, 1);
  StartWidgetMotionDefault(scene + 0x4334c, 196, 5, 128, 134, 1);
  StartWidgetMotionDefault(scene + 0x4334c, 206, 5, 128, 120, 1);
  StartWidgetMotionDefault(scene + 0x4334c, 216, 6, 128, 120, 1);
  StartWidgetMotionDefault(scene + 0x4334c, 226, 7, 128, 120, 1);
  scene[0x43354] = (scene[0x43354] & ~2);
  SetControlVisibility(scene + 0x43328, 1);
  SetSpriteAnimationIndex(scene + 0x436d0, 12);
  *(short *)(scene + 0x43774) = 40;
  *(short *)(scene + 0x4361c) = 42;
  *(short *)(scene + 0x4361e) = 22;
  SetControlVisibility(scene + 0x43608, 1);
  for (int i = 0; i < 2; ++i) {
    AttachChildToVector_02010eb0(scene + 0x262c, scene + 0x43328 + i * 368);
  }
  AttachChildToVector_02010eb0(scene + 0x262c, scene + 0x43608);
  PlaySoundEffectAlt(scene + 0x411c8, 16);
  ApplySpriteIfEnabled(scene + 0x411c8, 506);
  LoadPaletteFromBuffer(target_021a0a6c + 12 * GetSpriteShapeSizeIndex(20), target_021f18a0,
                  0);
  LoadPaletteFromBuffer(target_021a0a6c + 12 * GetSpriteShapeSizeIndex(36), target_021f18a0,
                  0);
  LoadPaletteFromBuffer(target_021a0a6c + 12 * GetSpriteShapeSizeIndex(24),
                  target_021f04b8[*(int *)(scene + 0x4475c)], 0);
  LoadPaletteFromBuffer(target_021a0a6c + 12 * GetSpriteShapeSizeIndex(40),
                  target_021f04b8[*(int *)(scene + 0x4475c)], 0);
  *(int *)(scene + 0x4475c) = 0;
  *(int *)(scene + 0x44748) = 0;
  *(int *)(scene + 0x4474c) = 0;
  *(int *)(scene + 0x44750) = 0;
  PlaySoundEffect(scene + 0x462fc, 581);
  SetTrackTempoAndPitch(scene, scene + 0x462fc);
}
