/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseRefCounted main_020b1fa8_usa_typed
/* NAMES END */
typedef unsigned int u32;

int  ReleaseRefCounted(int a1)
{
  int v1; 

  v1 = *(u32 *)(a1 + 8) - 1;
  *(u32 *)(a1 + 8) = v1;
  if ( v1 == 0 && a1 != 0 )
    return (*(int ( **)(int))(*(u32 *)a1 + 4))(a1);
  return a1;
}

