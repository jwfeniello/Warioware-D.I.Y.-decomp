#include "wwdiy/job_editor.h"

extern JobPart **gJobParts[JOB_COUNT];
extern int gJobSelectedPart;

/* Returns the chosen part (gJobSelectedPart) of the editor's job. */
JobPart *GetSelectedJobPart(JobEditor *editor)
{
  return gJobParts[editor->job][gJobSelectedPart];
}
