/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PositionObjectSpriteOverlays main_02033068_usa_PositionObjectSpriteOverlays
#define SetSpriteAnimationIndex target_0200aa2c
#define UpdateObjectAnimationRecord target_02033140
#define GetObjectAnimationByte16 target_02031458
#define GetObjectAnimationByte15 target_020310a4
/* NAMES END */
typedef unsigned char u8;
struct Flags {
  u8 bit0 : 1, pad : 2, bit3 : 1, rest : 4;
};
struct OAM {
  unsigned short rest : 10, priority : 2, other : 4;
};
extern "C" {
extern int target_020b7d60[];
void SetSpriteAnimationIndex(u8 *, short), UpdateObjectAnimationRecord(u8 *);
int GetObjectAnimationByte16(u8 *, int, int), GetObjectAnimationByte15(u8 *, int, int);
}

extern "C" void PositionObjectSpriteOverlays(u8 *sprite) {
  u8 *guide = (*(u8 **)(sprite + 0x104));
  if (guide) {
    int offset = ((*(int *)(sprite + 0x114) + 1) * 16) / 2;
    int gy = (*(short *)(sprite + 0x16)) - offset;
    int gx = (*(short *)(sprite + 0x14)) + offset;
    *(short *)(guide + 0x14) = gx;
    *(short *)(guide + 0x16) = gy;
    guide = (*(u8 **)(sprite + 0x104));
    SetSpriteAnimationIndex(guide + 0xc8, (short)(guide[0xbc] + sprite[0x101]));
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
