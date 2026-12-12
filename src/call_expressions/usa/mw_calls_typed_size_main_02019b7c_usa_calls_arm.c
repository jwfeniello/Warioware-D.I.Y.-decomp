/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseChannelSlotByPointer main_02019b7c_usa_calls
#define MemCopyWrapper target_0201856c_a1
#define ReleaseChannelSlot target_0201c6ac_a3
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

extern void MemCopyWrapper(s32);
extern void ReleaseChannelSlot(void *, u32, s32);

void  ReleaseChannelSlotByPointer(void *a1, void *a2)
{
  unsigned int i; 

  if ( a2 == 0 )
    MemCopyWrapper(0x572);
  for ( i = 0; i < 0x10; ++i )
  {
    if ( *((void **)a1 + i + 1400) == a2 )
    {
      ReleaseChannelSlot(a1, i, 0);
      return;
    }
  }
}

