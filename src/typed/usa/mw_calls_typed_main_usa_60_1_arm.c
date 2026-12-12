/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsButtonJustReleased main_02005a2c_usa_typed
#define GetTouchPosition main_020059b4_usa_typed
#define IsButtonJustPressed main_020059e8_usa_typed
#define GetTouchHistoryEntry target_02005950
/* NAMES END */
typedef unsigned int u32;

extern unsigned short * GetTouchHistoryEntry();

int  IsButtonJustReleased(void *a1, int a2)
{
  return GetTouchHistoryEntry(a1, a2 + 1)[2] != 0 && GetTouchHistoryEntry(a1, a2)[2] == 0;
}

unsigned short * GetTouchPosition(void *a1)
{
  if ( *((u32 *)a1 + 517) == 1 )
    return GetTouchHistoryEntry(a1, 0);
  else
    return (unsigned short *)((char *)a1 + 2056);
}

int  IsButtonJustPressed(void *a1, int a2)
{
  return GetTouchHistoryEntry(a1, a2 + 1)[2] == 0 && GetTouchHistoryEntry(a1, a2)[2] != 0;
}

