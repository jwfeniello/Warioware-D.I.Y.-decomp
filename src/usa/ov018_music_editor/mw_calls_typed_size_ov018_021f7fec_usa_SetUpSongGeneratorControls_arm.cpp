/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetUpSongGeneratorControls ov018_021f7fec_usa_SetUpSongGeneratorControls
#define SetEntryAnimation target_02011960
#define AddDisplayChild target_02010eb0
#define PushMotionKeyframe target_0200d78c
#define SetControlVisibility target_0200ea20
#define NNS_G2dGetAnimSequenceByIdx target_02088374
#define str_Menu_GTS target_0220cb34
#define str_GTSEMaestro_NSCR target_0220cb40
#define SetUpSongGeneratorControls_data_022007c4 target_022007c4
#define SetUpSongGeneratorControls_data_02200d18 target_02200d18
#define SetRomDirectory target_0200136c
#define LoadScreenTilemap target_02009380
#define AttachSpriteWidgetToVector target_020114b0
#define ClearMotion target_0200d814
#define JumpObjectMotionToStart target_0200e47c
/* NAMES END */
#include "generated/prompt_positions.h"
#include "wwdiy/music_editor.h"
extern "C" {
extern MemberCallbackRecord target_0220c3dc[]; /* the panel's callback table */
/* Layout records of the six widget arrays. */
extern u8 str_Menu_GTS[], str_GTSEMaestro_NSCR[], target_0220c634[],
    target_0220c774[], target_0220c8f4[], SetUpSongGeneratorControls_data_022007c4[], target_0220c574[],
    SetUpSongGeneratorControls_data_02200d18[];
void SetRomDirectory(void *), LoadScreenTilemap(void *, void *, int, int),
    AttachSpriteWidgetToVector(void *, void *, void *, int, void *, int, int, int),
    SetEntryAnimation(void *, int, int), SetControlVisibility(void *, int),
    ClearMotion(void *),
    PushMotionKeyframe(void *, unsigned short, int, int, int, int, int),
    JumpObjectMotionToStart(void *), AddDisplayChild(void *, void *);
u8 *NNS_G2dGetAnimSequenceByIdx(int, int);
}

/* An animation as NNS_G2dGetAnimSequenceByIdx returns it: a frame count and the
 * frames, 8 bytes each with the frame's duration at +4. */
struct Animation {
  unsigned short frameCount;
  u8 pad2[0xC - 2];
  u8 *frames;
};
#define FRAME_DURATION(animation, i) (*(unsigned short *)((animation)->frames + (i) * 8 + 4))

/* Attaches `count` widgets to list `list` from the layout records
 * `layout`, with the panel as owner, and hides the list. */
#define ATTACH(list, widgets, layout, count)                                    \
  AttachSpriteWidgetToVector(&panel->list, panel->widgets, layout, count, panel, panel->paramD8, \
                             panel->animationFile, (unsigned short)panel->paramE0); \
  panel->list.owner = panel;                                                     \
  SetControlVisibility(&panel->list, 0)

/* Sets up the song generator panel: loads its resources and tilemap,
 * attaches the six widget arrays to their lists (all hidden), with the
 * option widgets at animation animBase and the first option and the
 * cursors' choices at 0. widgets21FC[2] gets a motion that waits for the
 * length of widgets21FC[1]'s animation (30 frames if it has no layout),
 * widgets2724[0] four callbacks from the panel's table, and the lists are
 * attached to the prompt and the prompt to the panel. */
extern "C" void SetUpSongGeneratorControls(SongGeneratorPanel *panel) {
  SetRomDirectory(str_Menu_GTS);
  LoadScreenTilemap(panel->tilemap, str_GTSEMaestro_NSCR, 0, 0);
  panel->promptOwner = panel;
  SetControlVisibility(panel->prompt, 0);
  ATTACH(randomPrompt, randomOptions, target_0220c634, 5);
  panel->randomOptions[2].value = 0;
  for (int i = 0; i < 5; ++i)
    SetEntryAnimation(&panel->randomOptions[i], 0, panel->animBase);
  SetEntryAnimation(panel->randomOptions, 0, panel->animBase + 1);
  ATTACH(levelPrompt, levelOptions, target_0220c774, 6);
  panel->levelOptions[3].value = 0;
  for (int i = 0; i < 6; ++i)
    SetEntryAnimation(&panel->levelOptions[i], 0, panel->animBase);
  SetEntryAnimation(panel->levelOptions, 0, panel->animBase + 1);
  ATTACH(stylePrompt, styleOptions, target_0220c8f4, 9);
  panel->styleOptions[6].value = 0;
  for (int i = 0; i < 9; ++i)
    SetEntryAnimation(&panel->styleOptions[i], 0, panel->animBase);
  SetEntryAnimation(panel->styleOptions, 0, panel->animBase + 1);
  ATTACH(list2124, widgets21FC, SetUpSongGeneratorControls_data_022007c4, 3);
  for (int i = 0; i < 3; ++i)
    SetEntryAnimation(&panel->widgets21FC[i], 0, panel->animBase);
  const ArrangementLayout *layout = panel->widgets21FC[1].layout;
  unsigned short duration = 30;
  if (layout) {
    Animation *animation =
        (Animation *)NNS_G2dGetAnimSequenceByIdx(panel->animationFile, (unsigned short)layout->animation);
    int total = 0;
    unsigned short frameCount = animation->frameCount;
    for (unsigned i = 0; i < frameCount; ++i)
      total += FRAME_DURATION(animation, i);
    duration = total;
  }
  u8 *motion = panel->widgets21FC[2].motion;
  if (motion) {
    ClearMotion(motion);
    PushMotionKeyframe(motion, 0, -1, 256, 0, 0, 0);
    PushMotionKeyframe(motion, duration, -1, 0, 0, 0, 1);
    PushMotionKeyframe(motion, duration + 30, -1, 0, 0, 0, 1);
    /* motionFlags through the motion pointer (+8 = widget +0x2C); the
     * member form compiles differently. */
    motion[8] &= ~2;
  }
  JumpObjectMotionToStart(&panel->widgets21FC[2]);
  ATTACH(list264C, widgets2724, target_0220c574, 3);
  for (int i = 0; i < 3; ++i)
    SetEntryAnimation(&panel->widgets2724[i], 0, panel->animBase);
  *(MemberCallbackRecord *)&panel->widgets2724[0].callback6C = target_0220c3dc[25];
  *(MemberCallbackRecord *)&panel->widgets2724[0].callback7C = target_0220c3dc[31];
  *(MemberCallbackRecord *)&panel->widgets2724[0].callback84 = target_0220c3dc[15];
  *(MemberCallbackRecord *)&panel->widgets2724[0].callback64 = target_0220c3dc[28];
  ATTACH(summaryList, summary, SetUpSongGeneratorControls_data_02200d18, 6);
  for (int i = 0; i < 6; ++i)
    SetEntryAnimation(&panel->summary[i], 0, panel->animBase);
  AddDisplayChild(panel->prompt, &panel->randomPrompt);
  AddDisplayChild(panel->prompt, &panel->levelPrompt);
  AddDisplayChild(panel->prompt, &panel->stylePrompt);
  AddDisplayChild(panel->prompt, &panel->list2124);
  AddDisplayChild(panel->prompt, &panel->list264C);
  AddDisplayChild(panel->prompt, &panel->summaryList);
  AddDisplayChild(panel, panel->prompt);
}
