/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_MOV_MBP_MemInit ov030_0223effc_usa_typed
#define gMovMbp target_022557c0
#define DWCi_MOV_WH_MemInit target_0223fc94
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* Takes the work of the Download Play parent and clears what is remembered
 * between two sessions. */
void DWCi_MOV_MBP_MemInit(MovMbpWork *work)
{
    gMovMbp = work;
    DWCi_MOV_WH_MemInit(work->wireless);
    gMovMbp->mbBufferUsed = 0;
    gMovMbp->fileBufferUsed = 0;
}
