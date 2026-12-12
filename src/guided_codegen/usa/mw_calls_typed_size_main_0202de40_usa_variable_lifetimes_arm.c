/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CountActiveRuleEntries main_0202de40_usa_variable_lifetimes
#define ReadRuleBits target_0202d690
#define ClampUnsigned_0202dcec target_0202dcec
/* NAMES END */
typedef unsigned int u32;

extern unsigned int ReadRuleBits();
extern unsigned int ClampUnsigned_0202dcec();

int  CountActiveRuleEntries(int a1)
{
  int v2; 
  int v1; 
  unsigned int v3; 

  v1 = 0;
  v2 = a1 + 48;
  while ( v1 < 6 )
  {
    v3 = ReadRuleBits(v2 + 12 * v1, 0, 4);
    if ( ClampUnsigned_0202dcec(v3, 0, 7u) == 0 )
      break;
    ++v1;
  }
  return v1;
}
