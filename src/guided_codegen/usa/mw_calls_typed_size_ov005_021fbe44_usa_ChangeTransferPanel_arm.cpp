/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ChangeTransferPanel ov005_021fbe44_usa_ChangeTransferPanel
#define gNoCallback target_020bfc00
#define SetSpriteAnimationIndex target_0200aa2c
#define IsTransferSendModeActive target_021fa288
#define SetTransferPromptEnabled target_02201bec
#define SetTransferPromptCallback target_021fc004
#define HideTransferPanelControls3 target_02201c78
#define HideTransferPanelControls4 target_02202574
#define SetControlVisibility target_0200ea20
#define IsTransferReceiveModeActive target_021ea9f4
/* NAMES END */
typedef unsigned char u8;
struct Screen;
typedef void (Screen::*Action)(int, u8, int);
struct Widget {
  u8 body[32], flags, tail[335];
};
extern "C" {
extern Action gNoCallback;
void SetTransferPromptEnabled(u8 *, int, int), SetTransferPromptCallback(u8 *, int, Action),
    HideTransferPanelControls3(u8 *), HideTransferPanelControls4(u8 *), SetSpriteAnimationIndex(u8 *, short),
    SetControlVisibility(u8 *, int);
int IsTransferSendModeActive(u8 *), IsTransferReceiveModeActive(u8 *);
}
struct PanelIcon {
  u8 prefix[200], animation[168];
};

extern "C" void ChangeTransferPanel(u8 *s) {
  s[0x254f] = 1;
  *(int *)(s + 0x255c) = 0;
  if (*(Action *)(s + 0x253c))
    (((Screen *)s)->**(Action *)(s + 0x253c))(0, s[0x254c], 0);
  SetTransferPromptEnabled(s, 0, 0);
  SetTransferPromptCallback(s, 0, gNoCallback);
  *(int *)(s + 0x2534) = 0;
  HideTransferPanelControls3(s);
  for (int i = 0; i < 23; ++i)
    ((Widget *)(s + 0x4adc))[i].flags &= ~128;
  HideTransferPanelControls4(s);
  if (*(Action *)(s + 0x2544))
    (((Screen *)s)->**(Action *)(s + 0x2544))(1, s[0x254c], 0);
  *(Action *)(s + 0x253c) = *(Action *)(s + 0x2544);
  *(Action *)(s + 0x2544) = gNoCallback;
  s[0x254f] = 0;
  PanelIcon *icons = (PanelIcon *)(s + 0x27dc);
  short icon = 0;
  u8 *w = (u8 *)(icons + 4);
  if (IsTransferSendModeActive(s))
    icon = 44;
  else if (IsTransferReceiveModeActive(s))
    icon = 45;
  SetSpriteAnimationIndex(w + 200, icon);
  SetControlVisibility(w, icon != 0);
  u8 *base = s + 0x27dc;
  short label = 47;
  if (IsTransferSendModeActive(s))
    label = 48;
  SetSpriteAnimationIndex(base + 0x3a8, label);
}
