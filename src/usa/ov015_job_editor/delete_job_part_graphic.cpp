#include "wwdiy/job_editor.h"
#include "wwdiy/save.h"
extern "C" {
extern SaveManagerHigh gSaveManagerHigh;
extern int gJobSelectedPart;
JobPart *GetJobPart(JobEditor *, int);
void CopyObjectFrameTiles(u8 *game, u8 *source, int object, int animation, int frame),
    target_020307e8(u8 *game, int part), RefreshJobPartIcons(JobEditor *),
    DrawJobPartPreview(JobEditor *), UpdateJobDeleteButton(JobEditor *),
    DrawJobPartWithLayers(JobEditor *, int), PlaySoundEffect(u8 *, int);
}

/* JOB_CB_DELETE_PART, the yes of "Delete this job graphic?": copies the
 * chosen part's frame back from the job as shipped, marks the part
 * unpainted again (MarkGamePartUnpainted) and redraws the icons, the
 * preview and the delete button. */
extern "C" void DeleteJobPartGraphic(JobEditor *editor) {
  JobPart *part = GetJobPart(editor, gJobSelectedPart);
  u8 **game = (u8 **)&gSaveManagerHigh.writeRecord;
  CopyObjectFrameTiles(*game, editor->originalGame, part->object, part->animation, part->frame);
  target_020307e8(*game, gJobSelectedPart);
  RefreshJobPartIcons(editor);
  DrawJobPartPreview(editor);
  UpdateJobDeleteButton(editor);
  DrawJobPartWithLayers(editor, gJobSelectedPart);
  PlaySoundEffect(editor->sound, JOB_SOUND_PART_DELETED);
}
