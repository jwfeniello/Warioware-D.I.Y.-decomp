/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CommitQueuedStateTransitions main_02023464_usa_ast
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;

void CommitQueuedStateTransitions(u8 *arg0)
{
  s32 temp_r1;
  s32 var_r3;
  void *temp_r1_2;
  void *temp_r2;
  if ((*((u8 *) (((u8 *) arg0) + 0xF61))) == 0)
  {
    return;
  }
  var_r3 = 0;
  if ((*((u8 *) (((u8 *) arg0) + 0xF62))) == 0)
  {
    *((s32 *) (((u8 *) arg0) + 0xF1C)) = (s32) (*((s32 *) (((u8 *) arg0) + 0xF20)));
    do
    {
      temp_r2 = arg0 + (var_r3 * 4);
      temp_r1 = *((s32 *) (((u8 *) temp_r2) + 0xF24));
      var_r3 += 1;
      *((s32 *) (((u8 *) temp_r2) + 0xF20)) = temp_r1;
    }
    while (var_r3 < 0xF);
    *((s32 *) (((u8 *) arg0) + 0xF5C)) = 3;
  }
  else
  {
    do
    {
      temp_r1_2 = arg0 + (var_r3 * 4);
      *((s32 *) (((u8 *) temp_r1_2) + 0xF20)) = 3;
      var_r3 += 1;
    }
    while (var_r3 < 0x10);
  }
  *((s8 *) (((u8 *) arg0) + 0xF60)) = 0;
  *((u8 *) (((u8 *) arg0) + 0xF61)) = 0U;
  *((u8 *) (((u8 *) arg0) + 0xF62)) = 0U;
}

