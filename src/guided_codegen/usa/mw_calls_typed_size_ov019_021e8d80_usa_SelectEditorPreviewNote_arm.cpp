/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectEditorPreviewNote ov019_021e8d80_usa_SelectEditorPreviewNote
#define PlaySoundEffect target_02005ba4
#define SetEditorControlByIndex target_02206510
#define ReadRuleBits target_0202d690
#define ClampUnsigned_021e389c target_021e389c
#define MoveSpriteToObjectPos target_0200f144
#define DrawEditorOptionCaption target_021fe924
#define ResetEditorControls target_022061a0
#define ResetEditorIdleTimer target_02039d3c
/* NAMES END */
typedef unsigned char u8;
struct Flags {
  unsigned char low : 3, shown : 1, high : 4;
};
typedef void (*Play)(u8 *, int, int);
extern "C" {
int SetEditorControlByIndex(u8 *, int, int, int), ReadRuleBits(u8 *, int, int),
    ClampUnsigned_021e389c(int, int, int);
void MoveSpriteToObjectPos(u8 *, u8 *, int, int), DrawEditorOptionCaption(u8 *, int),
    ResetEditorControls(u8 *), PlaySoundEffect(u8 *, int), ResetEditorIdleTimer(u8 *);
}

struct Sound {
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void slot4();
  virtual void slot5();
  virtual void slot6();
  virtual void slot7();
  virtual void slot8();
  virtual void slot9();
  virtual void slot10();
  virtual void slot11();
  virtual void slot12();
  virtual void slot13();
  virtual void slot14();
  virtual void slot15();
  virtual void slot16();
  virtual void play(int, int);
};

extern "C" void SelectEditorPreviewNote(u8 *s, u8 *w) {
  if (SetEditorControlByIndex(s, *(int *)(s + 0x2b768), *(int *)(s + 0x2b76c),
                      *(int *)(s + 0x2b808)))
    return;
  if (*(int *)(s + 0x2b730) != 31 && *(int *)(s + 0x2b730) != 61 &&
      *(int *)(s + 0x2b80c) == w[0xbc])
    return;
  *(int *)(s + 0x2b80c) = w[0xbc];
  MoveSpriteToObjectPos(s + 0x176f8, w, 8, 4);
  int last = 0;
  for (int i = 0; i < 10; i++)
    if (((Flags *)(s + i * 0x170 + 0x168b8))->shown)
      last = i + 1;
  if (last != 10)
    DrawEditorOptionCaption(s, last);
  switch (*(int *)(s + 0x2b730)) {
  case 31:
  case 49:
    ResetEditorControls(s);
    PlaySoundEffect(s + 0x29d8, 14);
    break;
  case 61: {
    int note = ClampUnsigned_021e389c(
        ReadRuleBits(s + 0x2b7a0 + 12 * (*(int *)(s + 0x2b7ec)), 4, 8), 0,
        7);
    ((Sound *)(s + 0x5db80))->play(*(int *)(s + 0x2b80c) + 8 * note, 96);
    break;
  }
  default:
    PlaySoundEffect(s + 0x29d8, 14);
    break;
  }
  ResetEditorIdleTimer(s);
}
