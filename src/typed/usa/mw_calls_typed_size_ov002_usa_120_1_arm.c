/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshMenuEntryAndChildren ov002_021ea6d4_usa_typed
#define SeekControlAnimationToEnd target_0200e360
#define GetEntryAt target_0201168c
/* NAMES END */
typedef unsigned int u32;

extern unsigned int SeekControlAnimationToEnd();
extern void * GetEntryAt();

void  RefreshMenuEntryAndChildren(void *a1, int a2)
{
  unsigned int i; 
  void *v4; 

  SeekControlAnimationToEnd((void *)a2);
  for ( i = 0; i < *(u32 *)(a2 + 204); ++i )
  {
    v4 = GetEntryAt((void *)a2, i);
    SeekControlAnimationToEnd(v4);
  }
}

