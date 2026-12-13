/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetChildrenReceiver main_020116e0_usa_typed
#define SetWidgetListVisibility main_020116a4_usa_typed
#define GetDisplayChild target_0201168c
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned int u32;

extern void * GetDisplayChild();
extern void SetControlVisibility();

void  SetChildrenReceiver(void *a1, int a2)
{
  unsigned int i; 

  for ( i = 0; i < *((u32 *)a1 + 51); ++i )
    *((u32 *)GetDisplayChild(a1, i) + 22) = a2;
}

void  SetWidgetListVisibility(void *a1, int a2)
{
  unsigned int i; 
  void *v5; 

  for ( i = 0; i < *((u32 *)a1 + 51); ++i )
  {
    v5 = GetDisplayChild(a1, i);
    SetControlVisibility(v5, a2);
  }
}

