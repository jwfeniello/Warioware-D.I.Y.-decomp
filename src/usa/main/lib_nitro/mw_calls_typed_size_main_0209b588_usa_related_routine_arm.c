/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WaitForPendingCardOps main_0209b588_usa_related_routine
#define OS_GetProcMode target_02094bd0
#define PXIi_HandlerRecvFifoNotEmpty target_0209725c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

extern s32 target_021d66e8;
extern u16 target_021d66cc;
s32 OS_GetProcMode(void);
void PXIi_HandlerRecvFifoNotEmpty(void);

extern int OS_GetProcMode(void);

void WaitForPendingCardOps(void)
{
  s32 *new_var;
  new_var = &target_021d66e8;
  if ((*((s32 *) (((u8 *) (&target_021d66cc)) + 0x1C))) == 0)
  {
    return;
  }
  do
  {
    if (OS_GetProcMode() == 0x12) PXIi_HandlerRecvFifoNotEmpty();
  }
  while ((*new_var) != 0);
}
