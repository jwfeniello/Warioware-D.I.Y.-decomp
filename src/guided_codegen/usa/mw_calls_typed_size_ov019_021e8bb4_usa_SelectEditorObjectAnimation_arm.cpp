/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectEditorObjectAnimation ov019_021e8bb4_usa_SelectEditorObjectAnimation
#define SetEditorControlByIndex target_02206510
#define GetObjectAnimationByte16 target_02031458
#define GetObjectAnimationByte15 target_020310a4
#define MoveSpriteToObjectPos target_0200f144
#define RefreshEditorFrameButtons target_022042d4
#define PlaySoundEffect target_02005ba4
#define ResetEditorIdleTimer target_02039d3c
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 *target_021cb850;
int SetEditorControlByIndex(u8 *, int, int, int), GetObjectAnimationByte16(u8 *, int, int),
    GetObjectAnimationByte15(u8 *, int, int);
void MoveSpriteToObjectPos(u8 *, u8 *, int, int), RefreshEditorFrameButtons(u8 *, int),
    PlaySoundEffect(u8 *, int), ResetEditorIdleTimer(u8 *);
}

extern "C" void SelectEditorObjectAnimation(u8 *s, u8 *w) {
  if (SetEditorControlByIndex(s, *(int *)(s + 0x2b768), *(int *)(s + 0x2b76c),
                      *(int *)(s + 0x2b808)))
    return;
  int anim = w[0xbc] - 20;
  u8 **data = &target_021cb850;
  if (GetObjectAnimationByte16(*data, *(int *)(s + 0x2b768), anim) <= 0)
    return;
  *(int *)(s + 0x2b818) = anim;
  *(int *)(s + 0x2b7fc) = GetObjectAnimationByte15(*data, *(int *)(s + 0x2b768), anim);
  MoveSpriteToObjectPos(s + 0x1b3a8, w, 8, 4);
  s[0x1020c] &= ~1;
  s[0x1037c] &= ~1;
  RefreshEditorFrameButtons(s, 0);
  PlaySoundEffect(s + 0x29d8, 14);
  ResetEditorIdleTimer(s);
}
