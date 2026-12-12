/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)
#include "wwdiy/music.h"


M2C_UNK target_02005ba4();
M2C_UNK target_0200ea20();
M2C_UNK target_020346e8();
M2C_UNK target_021f3560();
M2C_UNK target_021f374c();
M2C_UNK target_021f38f0();
M2C_UNK target_021f4510();
M2C_UNK target_021f4584();
M2C_UNK target_021f5ba0();
M2C_UNK target_021f66a4();
M2C_UNK target_021f6df4();
M2C_UNK target_021f6f18();
M2C_UNK target_021f719c();
extern s32 target_021a2bfc;
extern MusicSong *target_021a2c1c;
s32 target_021f7958();

/* Probably finishes copying a pattern in the song editor: copies the song
 * pattern of the copy source slot (editor field 0x1C604, stored by
 * BeginPatternCopySelection) over the pattern of the selected arrangement slot
 * (target_021a2bfc), saving an undo snapshot first (target_021f4584 is
 * SaveSongUndoSnapshot), then refreshes the arrangement bar images, time
 * digits and buttons. target_021a2c1c is gMusicSong,
 * target_021f719c is CopySoundPattern(editor, source, dest),
 * target_0200ea20 is SetControlVisibility. */
void ov018_021ef8f4_usa_ast(u8 *editor)
{
  MusicPattern *patterns;
  u8 *button;
  target_021f66a4(editor, 0);
  target_0200ea20(editor + 0xCADC, 1);
  target_0200ea20(editor + 0xCC4C, 1);
  target_021f4584(editor);
  patterns = target_021a2c1c->patterns;
  target_021f719c(editor, &patterns[*(s32 *)(editor + 0x1C604)], &patterns[target_021a2bfc]);
  target_021f6f18(editor);
  target_021f3560(editor);
  target_021f5ba0(editor, target_021a2bfc);
  target_021f38f0(editor);
  target_021f374c(editor);
  target_0200ea20(editor + 0xB844, 1);
  target_0200ea20(editor + 0xBD6C, 0);
  target_0200ea20(editor + 0xC124, 0);
  /* Two-step assignment needed to match the retail register use. */
  button = editor;
  button = button + 0xB91C;
  if (target_021f7958(editor) != 0)
  {
    target_0200ea20(button, 1);
  }
  else
  {
    target_0200ea20(button, 0);
  }
  editor[0x58] &= ~0x80;
  target_021f4510(editor);
  target_021f6df4(editor, target_021a2bfc, 0);
  target_021f5ba0(editor, target_021a2bfc);
  target_020346e8(editor + 0x1C5E4, target_021a2bfc << 5);
  target_02005ba4(editor + 0x25A0, 0x23);
}
