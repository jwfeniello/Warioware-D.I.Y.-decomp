typedef unsigned char u8;
struct Oam {
  unsigned short attr[4];
};
struct Manager {
  u8 bytes[48];
};
extern "C" {
extern Manager target_021a0ba8[];
extern int target_021a2708[];
void target_020892c4(Manager *, Oam *, int);
}

extern "C" void main_0200a514_usa_SubmitSpriteOamEntries(u8 *sprite,
                                                         unsigned flags,
                                                         Oam *entries,
                                                         int count) {
  int i;
  if (*(int *)(sprite + 0x1c) && *(short *)(sprite + 0x78) < 0)
    return;
  if (!*(int *)(sprite + 0x1c) && *(short *)sprite < 0)
    return;
  unsigned engine = flags & 16;
  unsigned offset = (engine ? 0 : 1) * 48;
  i = count - 1;
  while (i >= 0) {
    target_020892c4((Manager *)((u8 *)target_021a0ba8 + offset), entries + i,
                    sprite[0x16]);
    --i;
  }
  target_021a2708[engine ? 0 : 1] += count;
}
