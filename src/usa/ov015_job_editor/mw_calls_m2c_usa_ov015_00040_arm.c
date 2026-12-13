/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetJobPartShape ov015_021e19c0_usa_m2c
#define GetJobPart target_021e1a2c
/* NAMES END */
#include "wwdiy/job_editor.h"

/* Declared without parameters: the editor and part arrive in r0 and r1
 * untouched, so the call passes them on as they are. */
JobPart *GetJobPart();

/* Returns the shape of a part's frame sprite (enum JobPartShape) from its
 * width and height. */
unsigned int GetJobPartShape(void) {
    short height;
    short width;
    unsigned int shape;
    JobPart *part;

    part = GetJobPart();
    width = part->width;
    if ((int) width <= 32) {
        if ((int) part->height <= 32) {
            shape = JOB_SHAPE_32X32;
        } else {
            shape = JOB_SHAPE_32X64;
        }
        return shape;
    }
    if ((int) width <= 48) {
        return JOB_SHAPE_48;
    }
    height = part->height;
    if ((int) height <= 24) {
        return JOB_SHAPE_WIDE_24;
    }
    if ((int) height <= 32) {
        return JOB_SHAPE_WIDE_32;
    }
    if ((int) height <= 40) {
        return JOB_SHAPE_WIDE_40;
    }
    if ((int) height <= 48) {
        return JOB_SHAPE_WIDE_48;
    }
    return JOB_SHAPE_WIDE_TALL;
}
