/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TransferSetCommand5 main_02026844_usa_ghidra_infer
#define SetWorkerCommand5 target_02022434
/* NAMES END */
#include "wwdiy/transfer_worker.h"

extern unsigned int *SetWorkerCommand5();

/* Game-side wrapper: passes the arguments to SetWorkerCommand5
 * (0x02022434) on the worker of a holder (gTransferWorkerHolder style:
 * its first word is the worker). */
void TransferSetCommand5(TransferWorker **holder, int arg1, int arg2, int arg3, int arg4, int arg5)
{
  SetWorkerCommand5(*holder, arg1, arg2, arg3, arg4, arg5);
  return;
}
