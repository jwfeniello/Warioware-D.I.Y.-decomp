typedef unsigned char u8;
extern "C" {
extern u8 target_021a2760[], target_021e10ac[], target_021e10b0[];
void target_020b68d0(u8 *, int),
    target_0200131c(int, int *, int *, int *, int *), target_0200c034(u8 *),
    target_0200c250(u8 *, int, u8 *), target_0200c084(u8 *, u8 *),
    target_020388fc(u8 *, u8 *, u8 *, int, int, int, int, int),
    target_0200c05c(u8 *);
int target_0202d3c4(), target_0209c634(int *),
    target_020ab084(u8 *, const u8 *, ...);
u8 *target_0200c3cc(u8 *, int);
}

extern "C" void ov001_021e014c_usa_DisplayMenuDateAndTime(u8 *s) {
  u8 message[76];
  u8 yr[32], mo[32], dy[32], hr[32], mn[32];
  int time[3];
  int year, month, day, weekday;
  target_020b68d0(yr, 32);
  target_020b68d0(mo, 32);
  target_020b68d0(dy, 32);
  target_020b68d0(hr, 32);
  target_020b68d0(mn, 32);
  target_0200131c(target_0202d3c4(), &year, &month, &day, &weekday);
  int hour = 0, minute = 0;
  if (!target_0209c634(time)) {
    hour = time[0];
    minute = time[1];
  }
  target_0200c034(message);
  target_020ab084(yr, target_021e10ac, year + 2000);
  target_020ab084(mo, target_021e10ac, month);
  target_020ab084(dy, target_021e10ac, day);
  target_020ab084(hr, target_021e10ac, hour);
  target_020ab084(mn, target_021e10b0, minute);
  target_0200c250(message, 6, yr);
  target_0200c250(message, 7, mo);
  target_0200c250(message, 13, dy);
  target_0200c250(message, 14, hr);
  target_0200c250(message, 15, mn);
  target_0200c084(message, target_0200c3cc(target_021a2760, 0x10005));
  target_020388fc(s, s + 0x2618, *(u8 **)(message + 4), 512, 1, 11, 12, 20);
  target_0200c05c(message);
}
