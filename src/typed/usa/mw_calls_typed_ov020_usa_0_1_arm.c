/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HasCurrentRoundEntryValue ov020_021e1980_usa_typed
#define GetTouchHistoryEntry target_02005950
/* NAMES END */
typedef unsigned int u32;

extern unsigned short * GetTouchHistoryEntry();

int  HasCurrentRoundEntryValue(int *a1)
{
  unsigned short *v1; 

  if ( a1[517] == 1 )
    v1 = GetTouchHistoryEntry(a1, 0);
  else
    v1 = (unsigned short *)(a1 + 514);
  return v1[2] != 0;
}

