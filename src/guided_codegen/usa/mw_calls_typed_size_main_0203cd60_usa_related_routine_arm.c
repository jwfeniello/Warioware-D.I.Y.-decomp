/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ValidateTextEditorLines main_0203cd60_usa_related_routine
#define GetUtf8SequenceLength target_020011ec
#define IsCharNull3 target_0203ce38
#define IsBlankChar target_0203ce5c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

s32 GetUtf8SequenceLength();
s32 IsCharNull3();
s32 IsBlankChar();

s32 ValidateTextEditorLines(void *arg0)
{
  s32 temp_r4;
  s32 temp_r5;
  s32 var_r6;
  var_r6 = 0;
  ;
  for (; var_r6 < *(int *)((u8 *)arg0+0xb4d8); var_r6 += 1)
  {
    temp_r4 = var_r6 * 3;
    GetUtf8SequenceLength((arg0 + 0xB4E0) + temp_r4);
    if (IsCharNull3(arg0, (arg0 + 0xB4E0) + temp_r4) != 0)
    {
      return 1;
    }
    if (IsBlankChar(arg0, (arg0 + 0xB4E0) + temp_r4) == 0)
    {
      return 0;
    }
  }

  return 1;
}
