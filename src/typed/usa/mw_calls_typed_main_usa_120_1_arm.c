/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSpriteIfActive main_02009ecc_usa_typed
#define UpdateNodeIfChanged target_02089b1c
/* NAMES END */
typedef unsigned int u32;

extern int UpdateNodeIfChanged();

void  UpdateSpriteIfActive(void *a1, int a2)
{
  if ( *((u32 *)a1 + 7) != 0 )
    UpdateNodeIfChanged((int)a1 + 32, a2);
}

