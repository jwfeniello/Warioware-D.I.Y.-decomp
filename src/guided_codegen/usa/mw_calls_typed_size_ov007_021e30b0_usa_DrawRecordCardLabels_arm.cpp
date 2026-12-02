typedef unsigned char u8;
typedef void (*Clear)(u8 *, int);
extern "C" {
extern u8 target_021a0a38[], target_021a0a30[];
void target_0203753c(u8 *, u8 *), target_0208b0c4(u8 *, u8 *, int, int, int),
    target_0203734c(u8 *, u8 *, u8 *, int, int),
    target_020175e4(u8 *, int, int, int, int, u8 *),
    target_0200aa2c(u8 *, short), target_0200ea20(u8 *, int),
    target_02011960(u8 *, int, int), target_01ff81c4(u8 *),
    target_01ff82f0(u8 *, int, int), target_02042e48(u8 *, u8 *, int),
    target_01ff8724(u8 *, int, int), target_01ff81fc(u8 *);
int target_0200aa84(u8 *);
}

extern "C" void ov007_021e30b0_usa_DrawRecordCardLabels(u8 *s) {
  u8 *rec = *(u8 **)(s + 0x11fb0);
  rec[0x34] = 0;
  target_0203753c(s + 0xe9ac, rec + 0x1c);
  int t = target_0200aa84(s + 0xebe4);
  u8 outer[24];
  target_0208b0c4(outer, (u8 *)0x6600000 + t * 128, 8, 2, 4);
  (*(Clear **)(outer + 20))[1](outer, 0);
  u8 context[16];
  target_0203734c(context, outer, target_021a0a38, 0, 1);
  rec = *(u8 **)(s + 0x11fb0);
  rec[0x5a] = 0;
  target_020175e4(context, 32, 9, 1, 0x212, rec + 0x48);
  target_0200aa2c(s + 0xf034, (short)((*(u8 **)(s + 0x11fb0))[0x101] + 52));
  if ((*(u8 **)(s + 0x11fb0))[0x100]) {
    target_0200aa2c(s + 0xf1a4, 71);
    target_0200ea20(s + 0xf0dc, 1);
  } else {
    target_0200aa2c(s + 0xf1a4, 72);
    target_0200ea20(s + 0xf0dc, 0);
  }
  target_02011960(s + 0xec8c, (*(u8 **)(s + 0x11fb0))[0xa5], 0);
  if (!(*(u8 **)(s + 0x11fb0))[0xa5]) {
    u8 buffer[40];
    target_01ff81c4(buffer);
    target_01ff82f0(buffer, 8, 4);
    int tile = target_0200aa84(s + 0xeec4);
    u8 inner[24];
    target_0208b0c4(inner, *(u8 **)(buffer + 4), 8, 4, 4);
    (*(Clear **)(inner + 20))[1](inner, 0);
    u8 label[16];
    target_0203734c(label, inner, target_021a0a30, 0, 2);
    rec = *(u8 **)(s + 0x11fb0);
    rec[0x47] = 0;
    u8 text[256];
    target_02042e48(text, rec + 0x35, 1);
    target_020175e4(label, 32, 16, 14, 0x412, text);
    target_01ff8724(buffer, 40, tile * 128);
    target_0200ea20(s + 0xedfc, 1);
    target_01ff81fc(buffer);
  } else
    target_0200ea20(s + 0xedfc, 0);
  int row = *(int *)(s + 0x11c40);
  int group = *(int *)((s + row * 4) + 0x11c44);
  u8 *item = s + group * 8;
  int slot = *(int *)(item + 0x11388) * 18 + *(int *)(item + 0x1138c);
  target_01ff8724(s + 0x17418 + slot * 40, 36, 0x3000);
}
