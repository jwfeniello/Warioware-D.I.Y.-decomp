#include "wwdiy/job_editor.h"
#include "wwdiy/graphics_editor.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_system.h"
extern "C" {
extern int gGraphicsEditObject, gGraphicsEditAnimation;
/* The message the graphics editor shows for the part (its label). */
extern int gGraphicsPartNameMessage;
/* GetBuiltinGameBPath(0, job), kept for the graphics editor. */
extern int gGraphicsPartSource;
/* Set while the graphics editor must not copy the part's region
 * (docs/graphics_editor.md). */
extern unsigned char target_021a2b63;
/* GraphicsAppState.game: the game being worked on. */
extern unsigned char *gSaveWriteRecord;
JobPart *GetSelectedJobPart(JobEditor *);
void EraseObjectFrameRect(unsigned char *, int, int, int, int, int, int, int),
    MarkGamePartPainted(unsigned char *, int);
int IsGamePartPainted(unsigned char *, int);
}

/* JOB_CB_PAINT_PART, run when the screen has faded out after the paint
 * button: opens the graphics editor (scene mode 11) on the chosen part,
 * an area of an object frame or of the background, in tiles. The first
 * time a part is painted its area is first cleared or copied
 * (EraseObjectFrameRect) and the part is marked painted. */
extern "C" void OpenJobPartPainter(JobEditor *editor) {
  RequestSceneMode(editor->base.manager, JOB_MODE_GRAPHICS_EDITOR);
  JobPart *part = GetSelectedJobPart(editor);
  if (part->object >= 0)
    gGraphicsEditTarget = GRAPHICS_EDIT_OBJECT_PART;
  else
    gGraphicsEditTarget = GRAPHICS_EDIT_BACKGROUND_PART;
  gGraphicsPartX = part->x / 8;
  gGraphicsPartY = part->y / 8;
  gGraphicsPartWidth = part->width / 8;
  gGraphicsPartHeight = part->height / 8;
  target_021a2b63 = 0;
  gGraphicsEditObject = part->object;
  gGraphicsEditAnimation = part->animation;
  gGraphicsEditFrame = part->frame;
  gGraphicsPartNameMessage = gJobSelectedPart + (editor->job * JOB_PARTS + JOB_MSG_PART_LABELS);
  gGraphicsPartSource = GetBuiltinGameBPath(0, editor->job);
  unsigned char **game = &gSaveWriteRecord;
  bool unpainted = IsGamePartPainted(*game, gJobSelectedPart) == 0;
  if (unpainted) {
    EraseObjectFrameRect(*game, part->object, part->animation, part->frame, part->x,
                    part->y, part->width, part->height);
    MarkGamePartPainted(*game, gJobSelectedPart);
  }
}
