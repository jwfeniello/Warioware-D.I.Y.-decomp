#include "wwdiy/job_editor.h"

extern JobPart **gJobParts[JOB_COUNT];

/* Returns part `part` of the editor's job, or null when the job has fewer
 * parts. */
JobPart *GetJobPart(JobEditor *editor, int part)
{
  return gJobParts[editor->job][part];
}
