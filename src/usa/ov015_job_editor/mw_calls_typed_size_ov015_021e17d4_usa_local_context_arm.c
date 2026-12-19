/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestoreJobPartIfEmpty ov015_021e17d4_usa_local_context
#define RestoreJobPartIfEmpty_bss_021c53a4 target_021c53a4
#define IsObjectFrameAreaEmpty target_0202d090
#define CopyObjectFrameTiles target_0202fd88
#define GetJobPart target_021e1a2c
#define gSaveWriteRecord target_021cb850
/* NAMES END */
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
