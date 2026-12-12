/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadMicrogameRuleBits main_02030d60_usa_ast
#define ReadRuleBits target_0202d690
/* NAMES END */
typedef unsigned int u32;

extern unsigned int ReadRuleBits();

int ReadMicrogameRuleBits(int a1, int a2)
{
  int v2;
  int v4;
  int v5;
  int i;
  unsigned int v7;
  unsigned int v8;
  v2 = 0;
  v4 = a1;
  v4 = v4 + 58809;
  while (v2 < 6)
  {
    for (i = 0; i < 6; ++i)
    {
      v5 = v4 + (6 * v2);
      v7 = ReadRuleBits(v5 + i, 0, 4);
      v8 = ReadRuleBits(v5 + i, 4, 4);
      if (v7 == 0)
      {
        break;
      }
      if (a2 == v8)
      {
        return 1;
      }
    }

    ++v2;
  }

  return 0;
}

