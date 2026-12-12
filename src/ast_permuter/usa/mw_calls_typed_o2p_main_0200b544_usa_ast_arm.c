/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SkipTextControlCode_0200b544 main_0200b544_usa_ast
/* NAMES END */
typedef unsigned int u32;

typedef int bool;
typedef unsigned char undefined;

int SkipTextControlCode_0200b544(undefined *arg0)
{
  char *pcVar1;
  if ((*(*((char **) arg0))) == '\x1a')
  {
    pcVar1 = (*((char **) arg0) = (*((char **) arg0)) + 1);
    *((char **) arg0) = pcVar1 + (*pcVar1);
    return 1;
  }
  return 0;
}

