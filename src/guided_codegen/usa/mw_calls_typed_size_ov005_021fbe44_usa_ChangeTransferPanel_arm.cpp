typedef unsigned char u8;
struct Screen;
typedef void (Screen::*Action)(int, u8, int);
struct Widget {
  u8 body[32], flags, tail[335];
};
extern "C" {
extern Action target_020bfc00;
void target_02201bec(u8 *, int, int), target_021fc004(u8 *, int, Action),
    target_02201c78(u8 *), target_02202574(u8 *), target_0200aa2c(u8 *, short),
    target_0200ea20(u8 *, int);
int target_021fa288(u8 *), target_021ea9f4(u8 *);
}
struct PanelIcon {
  u8 prefix[200], animation[168];
};

extern "C" void ov005_021fbe44_usa_ChangeTransferPanel(u8 *s) {
  s[0x254f] = 1;
  *(int *)(s + 0x255c) = 0;
  if (*(Action *)(s + 0x253c))
    (((Screen *)s)->**(Action *)(s + 0x253c))(0, s[0x254c], 0);
  target_02201bec(s, 0, 0);
  target_021fc004(s, 0, target_020bfc00);
  *(int *)(s + 0x2534) = 0;
  target_02201c78(s);
  for (int i = 0; i < 23; ++i)
    ((Widget *)(s + 0x4adc))[i].flags &= ~128;
  target_02202574(s);
  if (*(Action *)(s + 0x2544))
    (((Screen *)s)->**(Action *)(s + 0x2544))(1, s[0x254c], 0);
  *(Action *)(s + 0x253c) = *(Action *)(s + 0x2544);
  *(Action *)(s + 0x2544) = target_020bfc00;
  s[0x254f] = 0;
  PanelIcon *icons = (PanelIcon *)(s + 0x27dc);
  short icon = 0;
  u8 *w = (u8 *)(icons + 4);
  if (target_021fa288(s))
    icon = 44;
  else if (target_021ea9f4(s))
    icon = 45;
  target_0200aa2c(w + 200, icon);
  target_0200ea20(w, icon != 0);
  u8 *base = s + 0x27dc;
  short label = 47;
  if (target_021fa288(s))
    label = 48;
  target_0200aa2c(base + 0x3a8, label);
}
