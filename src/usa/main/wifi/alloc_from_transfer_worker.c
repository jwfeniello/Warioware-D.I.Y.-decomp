extern int AllocWorkerBuffer();
/* gTransferWorkerHolder (0x021a2b38): a 4-byte holder whose word is the
 * worker. */
extern unsigned char target_021a2b38[];
extern void TransferAssertFailed();

/* An allocation callback (probably the DWC allocator: category, size,
 * alignment): asserts an alignment of 0-32 and allocates `size` bytes
 * through the worker (AllocWorkerBuffer). */
void AllocFromTransferWorker(int category, int size, int alignment)
{
  if ((alignment < 0) || (0x20 < alignment)) {
    TransferAssertFailed(0x20b2);
  }
  AllocWorkerBuffer((unsigned char *)*(*(unsigned int **)target_021a2b38), size);
  return;
}
