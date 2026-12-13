/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetSelectedJobPart ov015_021e1a48_usa_ghidra
/* NAMES END */
#include "wwdiy/job_editor.h"

extern JobPart **gJobParts[JOB_COUNT];
extern int gJobSelectedPart;

/* Returns the chosen part (gJobSelectedPart) of the editor's job. */
JobPart *GetSelectedJobPart(JobEditor *editor)
{
  return gJobParts[editor->job][gJobSelectedPart];
}
