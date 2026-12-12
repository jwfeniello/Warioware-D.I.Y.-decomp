/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetEntryTextValue main_02042d58_usa_ast
#define GetEntryTextChar target_0202a6a0
/* NAMES END */
typedef unsigned int u32;
typedef unsigned short u16;

extern unsigned short GetEntryTextChar();

unsigned short GetEntryTextValue(void *a1, void *a2, int *a3, int a4)
{
  u32 new_var;
  if ((*(((u32 *) a1) + 115)) == 1)
  {
    new_var = *(((u32 *) a1) + 114);
    return GetEntryTextChar(a3, new_var, a4);
  }
  else
  {
    return *(((u16 *) a2) + 86);
  }
}

