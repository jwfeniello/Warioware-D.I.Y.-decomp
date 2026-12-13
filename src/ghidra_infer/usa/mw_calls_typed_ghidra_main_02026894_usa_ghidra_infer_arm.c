/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ForwardConnectionCommand main_02026894_usa_ghidra_infer
#define SetTransferCommandParams target_020224a0
/* NAMES END */
#include "wwdiy/transfer_worker.h"

extern unsigned int *SetTransferCommandParams();

/* Game-side wrapper: passes seven arguments to SetTransferCommandParams
 * (0x020224a0) on the worker of a holder (its first word is the worker). */
void ForwardConnectionCommand(TransferWorker **holder, int arg1, int arg2, int arg3, int arg4,
                              int arg5, int arg6, int arg7)
{
  SetTransferCommandParams(*holder, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
  return;
}
