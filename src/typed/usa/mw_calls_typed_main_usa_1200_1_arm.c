/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define memcmp target_020a8d1c
/* NAMES END */
typedef unsigned int u32;

extern int target_020521ac();
extern int memcmp();

void  main_0205218c_usa_typed(unsigned int *a1, unsigned int *a2, void *a3, void *a4)
{
  target_020521ac(a1 + 1, *a1, a2, a3, a4);
}

void  main_02053ddc_usa_typed(void *a1, void *a2)
{
  memcmp((unsigned char *)a1 + 16, (unsigned char *)a2 + 16, 16);
}

