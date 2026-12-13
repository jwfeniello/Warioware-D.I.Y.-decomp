/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyTransferThreeCharCode ov005_021deb70_usa_typed
#define GetMessageString target_0200c3cc
/* NAMES END */
typedef unsigned int u32;

extern signed char * GetMessageString();

void  CopyTransferThreeCharCode(char *a1, int a2)
{
  char *v4; 

  v4 = GetMessageString((int)((void *)0x21A2760u), 31);
  *a1 = v4[3 * a2];
  a1[1] = v4[3 * a2 + 1];
  a1[2] = v4[3 * a2 + 2];
}

