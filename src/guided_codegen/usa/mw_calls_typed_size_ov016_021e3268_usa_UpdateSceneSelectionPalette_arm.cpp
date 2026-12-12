/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneSelectionPalette ov016_021e3268_usa_UpdateSceneSelectionPalette
#define SetControlVisibility target_0200ea20
#define MoveSpriteToObjectPos target_0200f144
#define SeekControlAnimationToEnd target_0200e360
#define GetSpriteShapeSizeIndex target_02007eb0
#define gPalettes target_021a0a6c
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
struct Palette {
  int count;
  u16 *volatile colors;
  int flags;
};
extern "C" {
void SetControlVisibility(u8 *, int), MoveSpriteToObjectPos(u8 *, u8 *, int, int),
    SeekControlAnimationToEnd(u8 *);
int GetSpriteShapeSizeIndex(int);
extern Palette gPalettes[];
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

extern "C" void UpdateSceneSelectionPalette(u8 *scene,
                                                               int selection) {
  (*(int *)(scene + 0xc6c8)) = selection;
  if (selection >= 0 && selection < 8) {
    bool shown = ((Flags *)(scene + 0x32a0))->shown != 0;
    SetControlVisibility((scene + 0x3280), 1);
    MoveSpriteToObjectPos((scene + 0x3280),
                    scene + 0x2700 + (*(int *)(scene + 0xc6c8)) * 0x170, 8, 4);
    if (!shown)
      SeekControlAnimationToEnd((scene + 0x3280));
    Palette *p = &gPalettes[GetSpriteShapeSizeIndex(22)];
    assignField(p->colors[0],
                p->colors[target_021e421c[(*(int *)(scene + 0xc6c8))]]);
    ((Attribute *)(scene + 0x61cc))->palette = (u16)(*(int *)(scene + 0xc6c8));
  } else
    SetControlVisibility((scene + 0x3280), 0);
}