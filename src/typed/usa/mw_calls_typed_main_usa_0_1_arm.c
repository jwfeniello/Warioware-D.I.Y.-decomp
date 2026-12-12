/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SendCardCommandWaitReady main_02002c04_usa_typed
#define WriteCardCommand target_02002c8c
/* NAMES END */
typedef unsigned int u32;

extern int WriteCardCommand();

int  SendCardCommandWaitReady(unsigned char a1, int a2)
{
  if ( WriteCardCommand(a1, 0) == 0 )
    return 0;
  (*(volatile u32 *)0x40001A4u) = a2 | 0xA7000001;
  while ( ((*(volatile u32 *)0x40001A4u) & 0x800000) == 0 )
    ;
  return 1;
}

