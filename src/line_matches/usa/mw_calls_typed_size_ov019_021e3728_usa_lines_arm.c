/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleEditorPanelButton_021e3728 ov019_021e3728_usa_lines
#define ActivateButtonAndPlaySound target_02037bd4
#define ResetEditorIdleTimer target_02039d3c
#define BeginEditorPanelCloseTransition target_02204474
#define BeginEditorPanelReturnTransition target_02204da0
/* NAMES END */
typedef unsigned int u32;

typedef int bool;
typedef unsigned char undefined;
typedef unsigned int undefined4;
extern void ActivateButtonAndPlaySound();
extern void ResetEditorIdleTimer();
extern void BeginEditorPanelCloseTransition();
extern void BeginEditorPanelReturnTransition();

void HandleEditorPanelButton_021e3728(undefined *arg0,undefined *arg1)

{
  switch(*(undefined4 *)(arg0 + 0x2b730)) {
  case 0:
    break;
  case 1:
    break;
  case 2:
    break;
  case 3:
    break;
  case 4:
    break;
  case 5:
    break;
  case 6:
    break;
  case 7:
    break;
  case 8:
    break;
  case 9:
    break;
  case 10:
    break;
  case 0xb:
    break;
  case 0xc:
    return;
  case 0xd:
    return;
  case 0xe:
    break;
  case 0xf:
    break;
  case 0x10:
    break;
  case 0x11:
    break;
  case 0x12:
    break;
  case 0x13:
    break;
  case 0x14:
    break;
  case 0x15:
    break;
  case 0x16:
    break;
  case 0x17:
    break;
  case 0x18:
    break;
  case 0x19:
    break;
  case 0x1a:
    break;
  case 0x1b:
    break;
  case 0x1c:
    return;
  case 0x1d:
    return;
  case 0x1e:
    break;
  case 0x1f:
    break;
  case 0x20:
    break;
  case 0x21:
    break;
  case 0x22:
    break;
  case 0x23:
    break;
  case 0x24:
    break;
  case 0x25:
    break;
  case 0x26:
    break;
  case 0x27:
    break;
  case 0x28:
    break;
  case 0x29:
    break;
  case 0x2a:
    break;
  case 0x2b:
    break;
  case 0x2c:
    break;
  case 0x2d:
    break;
  case 0x2e:
    break;
  case 0x2f:
    break;
  case 0x30:
    break;
  case 0x31:
    break;
  case 0x32:
    break;
  case 0x33:
    break;
  case 0x34:
    break;
  case 0x35:
    break;
  case 0x36:
    break;
  case 0x37:
    break;
  case 0x38:
    break;
  case 0x39:
    break;
  case 0x3a:
    break;
  case 0x3b:
    break;
  case 0x3c:
    break;
  case 0x3d:
    break;
  case 0x3e:
    break;
  case 0x3f:
    return;
  case 0x40:
    break;
  case 0x41:
    return;
  case 0x42:
    break;
  case 0x43:
    break;
  default:
    return;
  }
  ActivateButtonAndPlaySound((int)arg0,arg1,'\0',1,0);
  if (arg0[0x2b854] == '\0') {
    BeginEditorPanelCloseTransition(arg0);
  }
  else {
    BeginEditorPanelReturnTransition(arg0);
  }
  ResetEditorIdleTimer(arg0);
code_r0x021e3894:
  return;
}

