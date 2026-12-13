/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WaitForPendingCardOps main_0209b588_usa_related_routine
#define OS_GetProcMode target_02094bd0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

extern s32 target_021d66e8;
extern u16 target_021d66cc;
s32 OS_GetProcMode(void);
void target_0209725c(void);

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
    if (OS_GetProcMode() == 0x12) target_0209725c();
  }
  while ((*new_var) != 0);
}
