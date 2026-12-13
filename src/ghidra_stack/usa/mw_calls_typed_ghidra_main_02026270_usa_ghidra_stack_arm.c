/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AllocFromTransferWorker main_02026270_usa_ghidra_stack
#define AllocWorkerBufferAligned target_020261ac
#define TransferAssertFailed target_02020b8c
/* NAMES END */
extern int AllocWorkerBufferAligned();
/* gTransferWorkerHolder (0x021a2b38): a 4-byte holder whose word is the
 * worker. */
extern unsigned char target_021a2b38[];
extern void TransferAssertFailed();

/* An allocation callback (probably the DWC allocator: category, size,
 * alignment): asserts an alignment of 0-32 and allocates `size` bytes
 * through the worker (AllocWorkerBufferAligned). */
void AllocFromTransferWorker(int category, int size, int alignment)
{
  if ((alignment < 0) || (0x20 < alignment)) {
    TransferAssertFailed(0x20b2);
  }
  AllocWorkerBufferAligned((unsigned char *)*(*(unsigned int **)target_021a2b38), size);
  return;
}
