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
