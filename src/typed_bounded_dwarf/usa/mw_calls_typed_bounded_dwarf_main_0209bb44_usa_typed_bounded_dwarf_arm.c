/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallWithTempHandler main_0209bb44_usa_typed_bounded_dwarf
#define SendPxiCommandLocked target_0209b928
#define WaitForFsSyncCompletion target_0209c420
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern int SendPxiCommandLocked();
extern u8 target_020c7fb4[];
extern void WaitForFsSyncCompletion();

int  CallWithTempHandler(int a1, int a2)
{
  int ( *v2)(); 

  v2 = (*(u32 *)target_020c7fb4);
  (*(u32 *)target_020c7fb4) = 0x0209b618u;
  WaitForFsSyncCompletion();
  (*(u32 *)target_020c7fb4) = v2;
  return SendPxiCommandLocked(14, 0, 0, a1, a2);
}

