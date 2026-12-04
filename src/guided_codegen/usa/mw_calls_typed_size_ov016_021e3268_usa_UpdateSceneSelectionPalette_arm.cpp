typedef unsigned char u8;
typedef unsigned short u16;
struct Palette {
  int count;
  u16 *volatile colors;
  int flags;
};
extern "C" {
void target_0200ea20(u8 *, int), target_0200f144(u8 *, u8 *, int, int),
    target_0200e360(u8 *);
int target_02007eb0(int);
extern Palette target_021a0a6c[];
extern const u8 target_021e421c[];
}
struct Flags {
  unsigned char low : 3, shown : 1, high : 4;
};
struct Attribute {
  unsigned short low : 12, palette : 4;
};

template <class Out, class T>
inline void assignField(Out &destination, const T &value) {
  destination = value;
}

extern "C" void ov016_021e3268_usa_UpdateSceneSelectionPalette(u8 *scene,
                                                               int selection) {
  (*(int *)(scene + 0xc6c8)) = selection;
  if (selection >= 0 && selection < 8) {
    bool shown = ((Flags *)(scene + 0x32a0))->shown != 0;
    target_0200ea20((scene + 0x3280), 1);
    target_0200f144((scene + 0x3280),
                    scene + 0x2700 + (*(int *)(scene + 0xc6c8)) * 0x170, 8, 4);
    if (!shown)
      target_0200e360((scene + 0x3280));
    Palette *p = &target_021a0a6c[target_02007eb0(22)];
    assignField(p->colors[0],
                p->colors[target_021e421c[(*(int *)(scene + 0xc6c8))]]);
    ((Attribute *)(scene + 0x61cc))->palette = (u16)(*(int *)(scene + 0xc6c8));
  } else
    target_0200ea20((scene + 0x3280), 0);
}