typedef unsigned char u8;
struct Flags {
  unsigned char lo : 3, clear : 1, mid : 2, high : 2;
};
extern "C" {
extern u8 target_021e55d4[], target_021e56a4[], target_021e5634[],
    target_021a2b3c[], target_021e545c[];
void target_021e009c(u8 *), target_0203553c(u8 *, u8 *), target_02002878(u8 *),
    target_020b6020(u8 *, int, int, void (*)(u8 *));
void target_01ff81fc(u8 *);
void target_02005b70(u8 *);
void target_02008c44(u8 *);
void target_0200cd04(u8 *);
void target_02012898(u8 *);
void target_02012908(u8 *);
}

extern "C" u8 *ov007_021debfc_usa_DestroySceneResources(u8 *s) {
  *(u8 **)s = target_021e55d4;
  *(u8 **)(s + 0x19054) = target_021e56a4;
  *(u8 **)(s + 0x38) = target_021e5634;
  target_021e009c(s);
  target_021a2b3c[5] &= ~8;
  target_021a2b3c[5] |= 192;
  target_020b6020(s + 0x17418, 180, 40, target_01ff81fc);
  target_020b6020(s + 0x157f8, 180, 40, target_01ff81fc);
  target_020b6020(s + 0x13bd8, 180, 40, target_01ff81fc);
  target_020b6020(s + 0x11fb8, 180, 40, target_01ff81fc);
  target_02005b70(s + 0xf358);
  target_02005b70(s + 0xf350);
  target_02005b70(s + 0xf348);
  target_020b6020(s + 0xf328, 4, 8, target_02005b70);
  target_02005b70(s + 0xf30c);
  target_0200cd04(s + 0xf270);
  target_020b6020(s + 0xe9ac, 6, 368, target_02012898);
  target_02012908(s + 0xe8d4);
  target_020b6020(s + 0xcc14, 20, 368, target_02012898);
  target_02012908(s + 0xcb3c);
  target_020b6020(s + 0xb43c, 16, 368, target_02012898);
  target_02012908(s + 0xb364);
  target_020b6020(s + 0xb1f4, 1, 368, target_02012898);
  target_02012908(s + 0xb11c);
  target_020b6020(s + 0xae3c, 2, 368, target_02012898);
  target_02012908(s + 0xad64);
  target_020b6020(s + 0xaa84, 2, 368, target_02012898);
  target_02012908(s + 0xa9ac);
  target_020b6020(s + 0x51fc, 61, 368, target_02012898);
  target_02012908(s + 0x5124);
  target_020b6020(s + 0x3fe4, 12, 368, target_02012898);
  target_02012908(s + 0x3f0c);
  target_020b6020(s + 0x321c, 9, 368, target_02012898);
  target_02012908(s + 0x3144);
  target_020b6020(s + 0x25c4, 8, 368, target_02012898);
  target_02012908(s + 0x24ec);
  target_02008c44(s + 0x24d8);
  target_0203553c(s, target_021e545c);
  target_02002878(s);
  return s;
}