#include "wwdiy/job_editor.h"
#include "wwdiy/decls/main_data.h"

extern JobPart **gJobParts[JOB_COUNT];

/* Returns the chosen part (gJobSelectedPart) of the editor's job. */
JobPart *GetSelectedJobPart(JobEditor *editor)
{
  return gJobParts[editor->job][gJobSelectedPart];
}
