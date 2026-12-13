/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WaitForPendingIrqWork main_0209b618_usa_ast
#define OS_GetIrqDisableFlag target_02094bc4
#define OS_GetProcMode target_02094bd0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

extern s32 target_021d66e8;
extern u16 target_021d66cc;
s32 OS_GetIrqDisableFlag();
s32 OS_GetProcMode(void);
void target_0209725c(void);

void WaitForPendingIrqWork(void)
{
  s32 *new_var;
  new_var = &target_021d66e8;
  if ((*((s32 *) (((u8 *) (&target_021d66cc)) + 0x1C))) == 0)
  {
    return;
  }
  do
  {
    if ((OS_GetIrqDisableFlag() != 0x80) && ((*((u16 *) 0x04000208)) != 0))
    {
      if (OS_GetProcMode() == 0x12)
      {
        goto block_8;
      }
    }
    else
    {
      block_8:
      target_0209725c();

    }
  }
  while ((*new_var) != 0);
}

