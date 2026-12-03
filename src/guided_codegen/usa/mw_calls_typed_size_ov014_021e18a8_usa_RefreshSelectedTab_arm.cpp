typedef unsigned char u8;
struct Attr {
  unsigned short low : 10, priority : 2, rest : 4;
};
extern "C" {
extern int target_021a2c10;
extern u8 target_021a2760[];
u8 *target_0200c3cc(u8 *, int);
void target_02017330(u8 *), target_021e1994(u8 *), target_021e1a10(u8 *),
    target_021e1ad0(u8 *);
}

extern "C" void ov014_021e18a8_usa_RefreshSelectedTab(u8 *s) {
  for (int i = 0; i < 2; i++) {
    u8 *widget = s + 0x2714 + i * 0x174;
    int priority = i != target_021a2c10;
    ((Attr *)(widget + 0x164))->priority = (u8)priority;
  }
  switch (target_021a2c10) {
  case 0:
    *(u8 **)(s + 0x2324) = target_0200c3cc(target_021a2760, 0x1b0001);
    break;
  case 1:
    *(u8 **)(s + 0x2324) = target_0200c3cc(target_021a2760, 0x1b0002);
    break;
  }
  target_02017330(s + 0x22e4);
  s[0x2334] = 1;
  target_021e1994(s);
  target_021e1a10(s);
  target_021e1ad0(s);
}
