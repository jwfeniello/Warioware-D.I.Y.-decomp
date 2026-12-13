/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshJobPartIcons ov015_021e13f8_usa_RefreshRuleFrameIcons_v0
#define SetControlVisibility target_0200ea20
#define SetSpritePosition_021dedc4 target_021dedc4
#define GetJobPart target_021e1a2c
#define GetJobPartShape target_021e19c0
#define SetSpriteAnimationIndex target_0200aa2c
#define gSaveManagerHigh target_021cad24
#define IsGamePartPainted target_02030b08
/* NAMES END */
#include "wwdiy/job_editor.h"
#include "wwdiy/save.h"
extern "C" {
extern SaveManagerHigh gSaveManagerHigh;
extern int gJobSelectedPart;
JobPart *GetJobPart(JobEditor *, int);
int GetJobPartShape(JobEditor *, int), IsGamePartPainted(u8 *, int);
void SetControlVisibility(SceneSprite *, int), SetSpriteAnimationIndex(u8 *, short),
    SetSpritePosition_021dedc4(SceneSprite *, short, short),
    target_021e15c8(JobEditor *, u8 *, JobPart *);
}

/* Shows the widgets of every part of the job and hides those of the
 * missing ones: the frame in the part's shape, the icon drawn from the
 * game (DrawJobPartIcon) and, for a painted part, the mark (one
 * look for JOB_SHAPE_WIDE_TALL, another for the rest), all at the part's
 * icon position. */
extern "C" void RefreshJobPartIcons(JobEditor *editor) {
  for (int i = 0; i < JOB_PARTS; i++) {
    if (!GetJobPart(editor, i)) {
      SetControlVisibility(&editor->partWidgets[JOB_PART_FRAME(i)], 0);
      SetControlVisibility(&editor->partWidgets[JOB_PART_ICON(i)], 0);
      SetControlVisibility(&editor->partWidgets[JOB_PART_MARK(i)], 0);
    } else {
      SceneSprite *frame = &editor->partWidgets[JOB_PART_FRAME(i)];
      SceneSprite *icon;
      SceneSprite *mark;
      SetControlVisibility(frame, 1);
      SetControlVisibility(&editor->partWidgets[JOB_PART_ICON(i)], 1);
      SetSpriteAnimationIndex(frame->image, GetJobPartShape(editor, i) + JOB_FRAME_ANIMATION);
      bool painted = !IsGamePartPainted((u8 *)gSaveManagerHigh.writeRecord, i);
      if (painted)
        SetControlVisibility(&editor->partWidgets[JOB_PART_MARK(i)], 1);
      else
        SetControlVisibility(&editor->partWidgets[JOB_PART_MARK(i)], 0);
      mark = &editor->partWidgets[JOB_PART_MARK(i)];
      int style;
      switch (GetJobPartShape(editor, i)) {
      case JOB_SHAPE_WIDE_TALL:
        style = 1;
        break;
      default:
      case 0: case 1: case 3: case 4: case 5: case 6: case 7: case 8:
        style = 0;
        break;
      }
      SetSpriteAnimationIndex(mark->image, style + JOB_MARK_ANIMATION);
      JobPart *part = GetJobPart(editor, i);
      icon = &editor->partWidgets[JOB_PART_ICON(i)];
      SetSpritePosition_021dedc4(frame, part->iconX, part->iconY);
      SetSpritePosition_021dedc4(icon, part->iconX, part->iconY);
      SetSpritePosition_021dedc4(mark, part->iconX, part->iconY);
      ((JobSpriteAttributes *)&icon->attributes)->priority = 1;
      target_021e15c8(editor, icon->image, part);
    }
  }
}
