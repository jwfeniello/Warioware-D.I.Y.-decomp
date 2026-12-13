/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearKeyboardTypedText main_0203ca54_usa_typed
/* NAMES END */
typedef unsigned int u32;

void  ClearKeyboardTypedText(void *a1)
{
  int v1; 
  int i; 
  char *v3; 

  v1 = 0;
  *((u32 *)a1 + 11575) = 0;
  do
  {
    for ( i = 0; i < 3; ++i )
    {
      v3 = (char *)a1 + 3 * v1 + i + 45056;
      v3[1248] = 0;
    }
    ++v1;
  }
  while ( v1 < 36 );
}

