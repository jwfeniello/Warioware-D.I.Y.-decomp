/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CheckRuleBitsSet main_0202e3b4_usa_ast
#define ReadRuleBits target_0202d690
#define ClampUnsigned_0202dcec target_0202dcec
/* NAMES END */
typedef unsigned int u32;

extern unsigned int ReadRuleBits();
extern unsigned int ClampUnsigned_0202dcec();

int CheckRuleBitsSet(int a1, int a2, int a3)
{
  int v3;
  int i;
  unsigned int v5;
  unsigned int v6;
  int v8;
  int v9;
  unsigned int v10;
  unsigned int v11;
  v3 = (a1 + (720 * a2)) + (120 * a3);
  for (i = 0; i < 6; ++i)
  {
    v5 = ReadRuleBits(v3 + (8 * i), 0, 4);
    if (ClampUnsigned_0202dcec(v5, 0, 6u) == 0)
    {
      break;
    }
    v6 = ReadRuleBits(v3 + (8 * i), 52, 2);
    if (ClampUnsigned_0202dcec(v6, 0, 2u) != 0)
    {
      return 1;
    }
  }

  v8 = 0;
  v9 = v3;
  v9 = v9 + 48;
  while (v8 < 6)
  {
    v10 = ReadRuleBits(v9 + (12 * v8), 0, 4);
    if (ClampUnsigned_0202dcec(v10, 0, 7u) == 0)
    {
      break;
    }
    v11 = ReadRuleBits(v9 + (12 * v8), 68, 2);
    if (ClampUnsigned_0202dcec(v11, 0, 2u) != 0)
    {
      return 1;
    }
    ++v8;
  }

  return 0;
}

