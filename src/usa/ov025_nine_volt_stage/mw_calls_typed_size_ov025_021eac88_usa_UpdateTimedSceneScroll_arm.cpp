/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NineVoltStage_UpdateRoundStart ov025_021eac88_usa_UpdateTimedSceneScroll
#define PlaySoundEffect target_02005ba4
#define SetTrackTempoAndPitch target_021e42ec
#define StartInterpolationReversed target_0200c558
#define PositionScrollingScene target_021ef944
#define UpdateScrollOffsetFromWidgetY target_021efc74
#define GetAbsoluteY target_0200eeec
/* NAMES END */

typedef unsigned char u8;
extern "C" {
int StartInterpolationReversed(int, int, int, int, int);
void PlaySoundEffect(u8 *, int);
void SetTrackTempoAndPitch(u8 *, u8 *), PositionScrollingScene(u8 *, int),
    UpdateScrollOffsetFromWidgetY(u8 *);
int GetAbsoluteY(u8 *);
}
extern "C" void NineVoltStage_UpdateRoundStart(u8 *scene, int time) {
  int frame = time >> 12;
  if (frame >= 11 && frame <= 45) {
    (*(int *)(scene + 0x44fdc)) = StartInterpolationReversed(frame, 11, 45, 0, 384 << 12);
    if (!scene[0x44ff8]) {
      PlaySoundEffect(scene + 0x44ff0, 0x118);
      SetTrackTempoAndPitch(scene, scene + 0x44ff0);
      scene[0x44ff8] = 1;
    }
  }
  if ((*(int *)(scene + 0x44fdc)) > (384 << 12))
    (*(int *)(scene + 0x44fdc)) = 384 << 12;
  PositionScrollingScene(scene, (*(int *)(scene + 0x44fdc)));
  UpdateScrollOffsetFromWidgetY(scene);
  if (!scene[0x44ff9] && GetAbsoluteY(scene + 0x42ecc) <= 104) {
    PlaySoundEffect(scene + 0x44ff0, 0x119);
    SetTrackTempoAndPitch(scene, scene + 0x44ff0);
    scene[0x44ff9] = 1;
  }
}
