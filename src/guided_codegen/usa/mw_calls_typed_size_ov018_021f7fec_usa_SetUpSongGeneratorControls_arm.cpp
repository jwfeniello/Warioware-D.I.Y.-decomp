/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetUpSongGeneratorControls ov018_021f7fec_usa_SetUpSongGeneratorControls
#define SetEntryAnimation target_02011960
#define AttachChildToVector_02010eb0 target_02010eb0
#define StartWidgetMotion target_0200d78c
#define SetControlVisibility target_0200ea20
#define GetArrayElement16 target_02088374
#define LoadTwoResources target_0200136c
#define LoadScreenTilemap target_02009380
#define AttachSpriteWidgetToVector target_020114b0
#define UpdateAnimationTimer target_0200d814
#define EnableButtonAndRefresh target_0200e47c
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
#include "wwdiy/music_editor.h"
extern "C" {
extern MemberCallbackRecord target_0220c3dc[]; /* the panel's callback table */
/* Layout records of the six widget arrays. */
extern u8 target_0220cb34[], target_0220cb40[], target_0220c634[],
    target_0220c774[], target_0220c8f4[], target_022007c4[], target_0220c574[],
    target_02200d18[];
void LoadTwoResources(void *), LoadScreenTilemap(void *, void *, int, int),
    AttachSpriteWidgetToVector(void *, void *, void *, int, void *, int, int, int),
    SetEntryAnimation(void *, int, int), SetControlVisibility(void *, int),
    UpdateAnimationTimer(void *),
    StartWidgetMotion(void *, unsigned short, int, int, int, int, int),
    EnableButtonAndRefresh(void *), AttachChildToVector_02010eb0(void *, void *);
u8 *GetArrayElement16(int, int);
}

/* An animation as GetArrayElement16 returns it: a frame count and the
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
  LoadTwoResources(target_0220cb34);
  LoadScreenTilemap(panel->tilemap, target_0220cb40, 0, 0);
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
  ATTACH(list2124, widgets21FC, target_022007c4, 3);
  for (int i = 0; i < 3; ++i)
    SetEntryAnimation(&panel->widgets21FC[i], 0, panel->animBase);
  const ArrangementLayout *layout = panel->widgets21FC[1].layout;
  unsigned short duration = 30;
  if (layout) {
    Animation *animation =
        (Animation *)GetArrayElement16(panel->animationFile, (unsigned short)layout->animation);
    int total = 0;
    unsigned short frameCount = animation->frameCount;
    for (unsigned i = 0; i < frameCount; ++i)
      total += FRAME_DURATION(animation, i);
    duration = total;
  }
  u8 *motion = panel->widgets21FC[2].motion;
  if (motion) {
    UpdateAnimationTimer(motion);
    StartWidgetMotion(motion, 0, -1, 256, 0, 0, 0);
    StartWidgetMotion(motion, duration, -1, 0, 0, 0, 1);
    StartWidgetMotion(motion, duration + 30, -1, 0, 0, 0, 1);
    /* motionFlags through the motion pointer (+8 = widget +0x2C); the
     * member form compiles differently. */
    motion[8] &= ~2;
  }
  EnableButtonAndRefresh(&panel->widgets21FC[2]);
  ATTACH(list264C, widgets2724, target_0220c574, 3);
  for (int i = 0; i < 3; ++i)
    SetEntryAnimation(&panel->widgets2724[i], 0, panel->animBase);
  *(MemberCallbackRecord *)&panel->widgets2724[0].callback6C = target_0220c3dc[25];
  *(MemberCallbackRecord *)&panel->widgets2724[0].callback7C = target_0220c3dc[31];
  *(MemberCallbackRecord *)&panel->widgets2724[0].callback84 = target_0220c3dc[15];
  *(MemberCallbackRecord *)&panel->widgets2724[0].callback64 = target_0220c3dc[28];
  ATTACH(summaryList, summary, target_02200d18, 6);
  for (int i = 0; i < 6; ++i)
    SetEntryAnimation(&panel->summary[i], 0, panel->animBase);
  AttachChildToVector_02010eb0(panel->prompt, &panel->randomPrompt);
  AttachChildToVector_02010eb0(panel->prompt, &panel->levelPrompt);
  AttachChildToVector_02010eb0(panel->prompt, &panel->stylePrompt);
  AttachChildToVector_02010eb0(panel->prompt, &panel->list2124);
  AttachChildToVector_02010eb0(panel->prompt, &panel->list264C);
  AttachChildToVector_02010eb0(panel->prompt, &panel->summaryList);
  AttachChildToVector_02010eb0(panel, panel->prompt);
}
