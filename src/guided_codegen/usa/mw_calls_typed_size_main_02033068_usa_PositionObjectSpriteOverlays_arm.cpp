typedef unsigned char u8;
struct Flags {
  u8 bit0 : 1, pad : 2, bit3 : 1, rest : 4;
};
struct OAM {
  unsigned short rest : 10, priority : 2, other : 4;
};
extern "C" {
extern int target_020b7d60[];
void target_0200aa2c(u8 *, short), target_02033140(u8 *);
int target_02031458(u8 *, int, int), target_020310a4(u8 *, int, int);
}

extern "C" void main_02033068_usa_PositionObjectSpriteOverlays(u8 *sprite) {
  u8 *guide = (*(u8 **)(sprite + 0x104));
  if (guide) {
    int offset = ((*(int *)(sprite + 0x114) + 1) * 16) / 2;
    int gy = (*(short *)(sprite + 0x16)) - offset;
    int gx = (*(short *)(sprite + 0x14)) + offset;
    *(short *)(guide + 0x14) = gx;
    *(short *)(guide + 0x16) = gy;
    guide = (*(u8 **)(sprite + 0x104));
    target_0200aa2c(guide + 0xc8, (short)(guide[0xbc] + sprite[0x101]));
    if ((*(short *)(sprite + 0x14)) + offset >= 32 &&
        (*(short *)(sprite + 0x14)) + offset <= 224 &&
        (*(short *)(sprite + 0x16)) - offset >= 32 &&
        (*(short *)(sprite + 0x16)) - offset <= 160)
      ((OAM *)((*(u8 **)(sprite + 0x104)) + 0x164))->priority = 0;
    else
      ((OAM *)((*(u8 **)(sprite + 0x104)) + 0x164))->priority = 2;
  }
  u8 *other = *(u8 **)(sprite + 0x108);
  if (other) {
    int y = (*(short *)(sprite + 0x16)), x = (*(short *)(sprite + 0x14));
    *(short *)(other + 0x14) = x;
    *(short *)(other + 0x16) = y;
  }
}
