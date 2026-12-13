/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WaitForPendingInterrupts main_0209b5c8_usa_ast
#define OS_GetIrqDisableFlag target_02094bc4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

extern s32 target_021d66e8;
extern u16 target_021d66cc;
s32 OS_GetIrqDisableFlag();
void target_0209725c(void);

void WaitForPendingInterrupts(void)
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
    }
    else
    {
      target_0209725c();
    }
  }
  while ((*new_var) != 0);
}

