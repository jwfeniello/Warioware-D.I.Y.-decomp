typedef unsigned int u32;
#include "wwdiy/job_editor.h"

/* The part flags of the game being worked on: gSaveManager.workBuffers[1]
 * + GAME_PART_UNPAINTED (wwdiy/microgame.h), 1 while a part is unpainted. */
extern char RestoreJobPartIfEmpty_bss_021c53a4;
extern int IsObjectFrameAreaEmpty();
extern int CopyObjectFrameTiles();
extern int GetJobPart();
/* GraphicsAppState.game: the game being worked on. */
extern void *gSaveWriteRecord;

/* If part `index`'s area is empty in the game being worked on, marks the
 * part unpainted and copies its frame back from the job as shipped. The
 * last two parameters are not used. */
void RestoreJobPartIfEmpty(JobEditor *editor, int index, unsigned int unused2,
                          unsigned int unused3) {
  JobPart *part;

  part = (JobPart *)GetJobPart(editor, index);
  if (!part)
    return;
  void **game = &gSaveWriteRecord;
  if (!IsObjectFrameAreaEmpty((*game), part->object, part->animation, part->frame,
                       part->x, part->y, part->width, part->height))
    return;
  (&RestoreJobPartIfEmpty_bss_021c53a4)[index] = 1;
  CopyObjectFrameTiles((*game), editor->originalGame, part->object, part->animation, part->frame);
}
