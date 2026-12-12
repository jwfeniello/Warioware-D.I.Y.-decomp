/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartPanelScrollTracks ov018_021e01e4_usa_StartPanelScrollTracks
#define StartWidgetMotionDefault target_0200d75c
#define UpdateAnimationTimer target_0200d814
#define gMusicEditTrack target_021a2c48
#define ToggleSoundSubPanel target_021e68f0
#define UpdateTrackSelectorSprite target_021eadfc
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern int gMusicEditTrack;
extern u8 target_02207820[];
void ToggleSoundSubPanel(void *, void *), UpdateTrackSelectorSprite(void *),
    UpdateAnimationTimer(void *),
    StartWidgetMotionDefault(void *, unsigned short, int, int, int, int);
}
struct Pair {
  int x, y;
};
struct Flags {
  unsigned char active : 1;
  unsigned char unused : 7;
};

extern "C" void StartPanelScrollTracks(u8 *scene) {
  u8 *first;
  u8 *second;
  u8 *third;
  short distance;
  if (((Flags *)(scene + 0x4b98))->active == 0) {
    ToggleSoundSubPanel(scene, 0);
    if (gMusicEditTrack != 4) {
      Pair pos = *(Pair *)(target_02207820 + 0x280);
      pos.y -= 112;
      *(int *)(scene + 0x4bc8) = pos.x;
      *(int *)(scene + 0x4bcc) = pos.y;
    }
  } else if (gMusicEditTrack != 4) {
    first = scene + 0x4B6C;
    second = scene + 0x4E4C;
    third = scene + 0x4CDC;
    distance = 0x46 - ((*(int *)(scene + 0x2B774)) * 0xD);
    UpdateAnimationTimer(first + 0x24);
    UpdateAnimationTimer(second + 0x24);
    UpdateAnimationTimer(third + 0x24);
    StartWidgetMotionDefault((first + 0x24), 0U, -1, 0, 0, 4);
    StartWidgetMotionDefault((first + 0x24), 8U, -1, 0, (int)distance, 0);
    StartWidgetMotionDefault((second + 0x24), 0U, -1, 0, 0, 4);
    StartWidgetMotionDefault((second + 0x24), 8U, -1, 0, (int)distance, 0);
    StartWidgetMotionDefault((third + 0x24), 0U, -1, 0, 0, 4);
    StartWidgetMotionDefault((third + 0x24), 8U, -1, 0, (int)distance, 0);
    (*(u8 *)(first + 0x2C)) = (u8)(((*(u8 *)(first + 0x2C)) & ~1) | 1);
    (*(u8 *)(second + 0x2C)) = (u8)(((*(u8 *)(second + 0x2C)) & ~1) | 1);
    (*(u8 *)(third + 0x2C)) = (u8)(((*(u8 *)(third + 0x2C)) & ~1) | 1);
    UpdateTrackSelectorSprite(scene);
  }
}
