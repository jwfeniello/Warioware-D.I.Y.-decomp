/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OS_VSPrintf main_02092ce4_usa_typed_bounded
#define OS_VSNPrintf target_02092d24
/* NAMES END */
typedef unsigned int u32;

extern int OS_VSNPrintf();

int  OS_VSPrintf(int a1, int a2, int a3)
{
  return OS_VSNPrintf((void *)a1, 0x7FFFFFFF, a2, a3);
}

