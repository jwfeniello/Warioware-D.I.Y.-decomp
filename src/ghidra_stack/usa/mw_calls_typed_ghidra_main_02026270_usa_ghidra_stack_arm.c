/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ForwardToTransferWorker main_02026270_usa_ghidra_stack
#define AllocWorkerBufferAligned target_020261ac
#define MemClearWrapper target_02020b8c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef int bool;
typedef unsigned char undefined;
extern s32 AllocWorkerBufferAligned();
extern u8 target_021a2b38[];
extern void MemClearWrapper();

void ForwardToTransferWorker(int arg0, int arg1, int slot_2)

{

  
  if ((slot_2 < 0) || (0x20 < slot_2)) {
    MemClearWrapper(0x20b2);
  }
  AllocWorkerBufferAligned((undefined *)*(*(u32 * *)target_021a2b38),arg1);
  return;
}

