/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenJobPartPainter ov015_021e0330_usa_OpenBoundedSceneEditor
#define gGraphicsEditTarget target_021a2c94
#define GetBuiltinGameBPath target_0202d284
#define CopyObjectFrameTileRegion target_0202cfec
#define gGraphicsPartX target_021a2bc4
#define gGraphicsPartY target_021a2b8c
#define gGraphicsPartWidth target_021a2c84
#define gGraphicsPartHeight target_021a2bc0
#define gGraphicsEditObject target_021a2bcc
#define gGraphicsEditAnimation target_021a2c8c
#define gGraphicsEditFrame target_021a2c88
#define gSaveWriteRecord target_021cb850
#define GetSelectedJobPart target_021e1a48
#define RequestSceneMode target_02002298
#define MarkGamePartPainted target_0202ed64
#define IsGamePartPainted target_02030b08
/* NAMES END */
#include "wwdiy/job_editor.h"
#include "wwdiy/graphics_editor.h"
extern "C" {
extern int gGraphicsEditTarget, gGraphicsPartX, gGraphicsPartY, gGraphicsPartWidth,
    gGraphicsPartHeight, gGraphicsEditObject, gGraphicsEditAnimation, gGraphicsEditFrame,
    gJobSelectedPart;
/* The message the graphics editor shows for the part (its label). */
extern int target_021a2bbc;
/* GetBuiltinGameBPath(0, job), kept for the graphics editor. */
extern int target_020c0b6c;
/* Set while the graphics editor must not copy the part's region
 * (docs/graphics_editor.md). */
extern unsigned char target_021a2b63;
/* GraphicsAppState.game: the game being worked on. */
extern unsigned char *gSaveWriteRecord;
JobPart *GetSelectedJobPart(JobEditor *);
void RequestSceneMode(void *, int),
    CopyObjectFrameTileRegion(unsigned char *, int, int, int, int, int, int, int),
    MarkGamePartPainted(unsigned char *, int);
int GetBuiltinGameBPath(int, int), IsGamePartPainted(unsigned char *, int);
}

/* JOB_CB_PAINT_PART, run when the screen has faded out after the paint
 * button: opens the graphics editor (scene mode 11) on the chosen part,
 * an area of an object frame or of the background, in tiles. The first
 * time a part is painted its area is first cleared or copied
 * (CopyObjectFrameTileRegion) and the part is marked painted. */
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
  target_021a2bbc = gJobSelectedPart + (editor->job * JOB_PARTS + JOB_MSG_PART_LABELS);
  target_020c0b6c = GetBuiltinGameBPath(0, editor->job);
  unsigned char **game = &gSaveWriteRecord;
  bool unpainted = IsGamePartPainted(*game, gJobSelectedPart) == 0;
  if (unpainted) {
    CopyObjectFrameTileRegion(*game, part->object, part->animation, part->frame, part->x,
                    part->y, part->width, part->height);
    MarkGamePartPainted(*game, gJobSelectedPart);
  }
}
