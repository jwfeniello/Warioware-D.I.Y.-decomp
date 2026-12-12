/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetChannelPeers main_0201f644_usa_typed
#define RequestChannelStateWithTouch target_0201f840
#define ResetChannelFlags target_0201ea30
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern int RequestChannelStateWithTouch();
extern void ResetChannelFlags();

void  ResetChannelPeers(void *a1)
{
  unsigned int i; 
  unsigned int v3; 

  ResetChannelFlags(a1);
  for ( i = 0; i < 6; ++i )
  {
    v3 = i + *((u32 *)a1 + 1821);
    *(u8 *)(v3 + 8) = -1;
  }
  RequestChannelStateWithTouch(a1);
}

