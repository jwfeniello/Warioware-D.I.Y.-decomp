typedef unsigned char u8;
extern "C" {
void target_0201ae58(u8 *, int, int, int, int), target_0201ba70(u8 *, u8),
    target_0201bb20(u8 *, int, int), target_0201b098(u8 *, int),
    target_0201c168(u8 *, int), target_020186dc(u8 *),
    target_0201cfc8(u8 *, int);
unsigned target_02094b6c();
void target_02094b80(unsigned);
}

extern "C" void main_0201a75c_usa_SetChannelActive(u8 *s, int id, int active) {
  int idle = s[4] == 0;
  if (idle && id) {
    if (active) {
      target_0201ae58(s, id, 1, 0, 0);
      target_0201ba70(s, id);
      target_0201bb20(s, 0, 1);
    } else {
      target_0201b098(s, id);
      volatile unsigned irq = target_02094b6c();
      target_0201c168(s, id);
      target_020186dc(s + 0x994 + id * 92);
      target_020186dc(s + 0xf54 + id * 92);
      *(unsigned short *)(s + 0x1518) &= ~(1 << id);
      target_02094b80(irq);
      target_0201cfc8(s, id);
      target_0201ae58(s, id, 0, 0, 0);
    }
  }
}
