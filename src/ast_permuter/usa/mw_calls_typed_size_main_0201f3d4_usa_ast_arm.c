/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SendWirelessTouchCommand main_0201f3d4_usa_ast
#define RequestChannelState target_0201ef74
#define GetTouchPanelStatus target_0209eabc
#define SendWirelessCommand30 target_020a0a8c
#define MemCopyWrapper target_0201856c
/* NAMES END */
typedef unsigned int u32;

extern int GetTouchPanelStatus();
extern int SendWirelessCommand30();
extern void MemCopyWrapper();
extern void RequestChannelState();

int SendWirelessTouchCommand(void *a1, unsigned short *a2)
{
  int v4;
  v4 = GetTouchPanelStatus();
  if (v4 == 0x8000)
  {
    MemCopyWrapper(7469);
    RequestChannelState(a1, 1);
    return 0;
  }
  else
    if (!(v4 != 0))
  {
    RequestChannelState(a1, 1);
    return 0;
  }
  else
  {
    while ((v4 & (1 << ((*a2) - 1))) == 0)
    {
      if ((++(*a2)) > 0x10u)
      {
        return 0;
      }
    }

    if (SendWirelessCommand30(0x0201fc64u, 3, 17, *a2, 0x1Eu) == 2)
    {
      return 1;
    }
    else
    {
      RequestChannelState(a1, 5);
      return 0;
    }
  }
}

