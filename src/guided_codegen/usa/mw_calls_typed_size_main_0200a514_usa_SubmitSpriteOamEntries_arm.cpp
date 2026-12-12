/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SubmitSpriteOamEntries main_0200a514_usa_SubmitSpriteOamEntries
#define gOamManagers target_021a0ba8
#define NNS_G2dEntryOamManExOam target_020892c4
/* NAMES END */
typedef unsigned char u8;
struct Oam {
  unsigned short attr[4];
};
struct Manager {
  u8 bytes[48];
};
extern "C" {
extern Manager gOamManagers[];
extern int target_021a2708[];
void NNS_G2dEntryOamManExOam(Manager *, Oam *, int);
}

extern "C" void SubmitSpriteOamEntries(u8 *sprite,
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
    NNS_G2dEntryOamManExOam((Manager *)((u8 *)gOamManagers + offset), entries + i,
                    sprite[0x16]);
    --i;
  }
  target_021a2708[engine ? 0 : 1] += count;
}
