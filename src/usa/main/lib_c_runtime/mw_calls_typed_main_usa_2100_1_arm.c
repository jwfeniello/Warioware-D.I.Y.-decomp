/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetupExceptionCatchInfo main_020b5d14_usa_typed
/* NAMES END */
typedef unsigned int u32;

void  SetupExceptionCatchInfo(unsigned char **a1, int a2, int a3)
{
  unsigned char *v3; 

  v3 = &a1[6][a2];
  *(u32 *)v3 = a1[1];
  *((u32 *)v3 + 1) = *a1;
  *((u32 *)v3 + 2) = a1[2];
  if ( **a1 == 42 )
  {
    *((u32 *)v3 + 3) = v3 + 16;
    *((u32 *)v3 + 4) = *(u32 *)a1[1] + a3;
  }
  else
  {
    *((u32 *)v3 + 3) = &a1[1][a3];
  }
}

