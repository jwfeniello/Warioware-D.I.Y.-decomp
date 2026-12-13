/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetJobPart ov015_021e1a2c_usa_ghidra
/* NAMES END */
#include "wwdiy/job_editor.h"

extern JobPart **gJobParts[JOB_COUNT];

/* Returns part `part` of the editor's job, or null when the job has fewer
 * parts. */
JobPart *GetJobPart(JobEditor *editor, int part)
{
  return gJobParts[editor->job][part];
}
