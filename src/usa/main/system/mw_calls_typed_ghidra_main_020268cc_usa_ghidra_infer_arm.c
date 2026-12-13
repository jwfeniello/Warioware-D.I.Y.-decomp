/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RequestTransferPageWrapper main_020268cc_usa_ghidra_infer
#define SetConnectionCommandParams target_020224dc
/* NAMES END */
#include "wwdiy/transfer_worker.h"

extern unsigned int *SetConnectionCommandParams();

/* Game-side wrapper: passes six arguments to SetConnectionCommandParams
 * (0x020224dc) on the worker of a holder (its first word is the worker). */
void RequestTransferPageWrapper(TransferWorker **holder, int arg1, int arg2, int arg3, int arg4,
                                int arg5, int arg6)
{
  SetConnectionCommandParams(*holder, arg1, arg2, arg3, arg4, arg5, arg6);
  return;
}
