/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyMusicPattern main_02031da4_usa_layout_values
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music.h"

/* Copies `count` bytes from `from` to `to` with the function's locals,
 * counting down and setting up the source first, as the retail loops do. */
#define COPY_BYTES(to, from, count) \
    left = (count); \
    in = (const u8 *)(from); \
    out = (u8 *)(to); \
    do { \
        left = left + -1; \
        *out = *in; \
        out = out + 1; \
        in = in + 1; \
    } while (left != 0)

/* Copies the MusicPattern `source` to `destination` part by part: the notes
 * and the drums (0x80 bytes each), the volumes and the pans (5 bytes each),
 * the instruments with the drum kit (5 bytes), then the five extra bytes
 * one by one. The bytes are copied unsigned. */
void CopyMusicPattern(MusicPattern *destination, const MusicPattern *source)
{
  int left;
  u8 *out;
  const u8 *in;

  COPY_BYTES(destination->notes, source->notes, sizeof(destination->notes));
  COPY_BYTES(destination->drums, source->drums, sizeof(destination->drums));
  COPY_BYTES(destination->volume, source->volume, MUSIC_TRACKS);
  COPY_BYTES(destination->pan, source->pan, MUSIC_TRACKS);
  COPY_BYTES(destination->instrument, source->instrument, MUSIC_TRACKS);
  ((u8 *)destination->extra)[0] = ((const u8 *)source->extra)[0];
  ((u8 *)destination->extra)[1] = ((const u8 *)source->extra)[1];
  ((u8 *)destination->extra)[2] = ((const u8 *)source->extra)[2];
  ((u8 *)destination->extra)[3] = ((const u8 *)source->extra)[3];
  ((u8 *)destination->extra)[4] = ((const u8 *)source->extra)[4];
  return;
}
