/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FormatDecimalWidth target_0224a764
/* NAMES END */
typedef unsigned int u32;

extern int target_02248fcc();
extern int FormatDecimalWidth();
extern void target_02214378();
extern void target_0224a720();

int  ov030_02249588_usa_compiler_versions(char *a1, char *a2)
{
  int result; 
  char v5[16]; 
  unsigned int v6[5]; 

  target_0224a720((int *)v6, 20);
  target_02214378(v6);
  result = 0;
  if ( *(unsigned long long *)v6 != 0 )
  {
    if ( FormatDecimalWidth(v5, v6[0], v6[1], 13) >= 0 )
    {
      target_02248fcc(a2, v5, 13);
      target_02248fcc(a1, (char *)0x27FFE0C, 4);
      return 1;
    }
    else
    {
      return 0;
    }
  }
  return result;
}

