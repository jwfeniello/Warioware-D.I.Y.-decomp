#include "wwdiy/menu_ui.h"
#include "wwdiy/widget.h"
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;

extern "C" {
int BuildSpriteOamEntries(SpriteImage *image, int target, SpriteOam *entries, int maximum);
void SubmitSpriteOamEntries(SpriteImage *image, int target, SpriteOam *entries, int count);
void CopyOamEntry(SpriteOam *to, const SpriteOam *from);
/* How many pixels lower the "new" mark is, one entry per tick. */
extern const s8 gShelfMediaBob[32];
}

struct AttributeAdjust {
  u16 tile : 10;
  u16 priority : 2;
  u16 palette : 4;
};
struct ControlFlags {
  u8 low : 3;
  u8 visible : 1;                  /* MENU_CONTROL_VISIBLE */
};
struct ShownFlag {
  u8 shown : 1;
};
#define CONTROL_VISIBLE(sprite) (((ControlFlags *)&(sprite).flags)->visible)
#define SHOWN(sprite) (((ShownFlag *)&(sprite).pad40)->shown)
#define FIRST_TILE(sprite) (((AttributeAdjust *)&(sprite).attributes)->tile)

/* The marks' tiles, counted from the image's first tile: a number for each
 * lock (4 tiles each), then the "new" mark and the smaller locks. */
#define MARK_TILE_NEW 12

/* ShelfMedia's DRAW (vtable slot 8): draws an item of the shelf, unless it
 * is hidden or off the screen. The package's cell gives two entries, the
 * first in `accentColor`, the second in `color`; when both colours are the
 * same, the first gets another shade of some of them. A mark (new, already
 * owned, or locked) is one more entry before them, a copy of the first with
 * other tiles; the "new" one bobs up and down. The special design and an
 * unplayed item have cells of their own; `unknown173` is added to the
 * palette of the special one. */
extern "C" void DrawShelfMedia(ShelfMedia *media) {
  SpriteOam entries[3];
  if (!CONTROL_VISIBLE(media->sprite))
    return;
  if (!SHOWN(media->sprite))
    return;
  if (media->sprite.screenX <= -16 || media->sprite.screenX >= 256 + 16 ||
      media->sprite.screenY <= -16 || media->sprite.screenY >= 192 + 16)
    return;
  SPRITE_IMAGE(&media->sprite)->x = media->sprite.screenX << 12;
  SPRITE_IMAGE(&media->sprite)->y = media->sprite.screenY << 12;
  int count = BuildSpriteOamEntries(SPRITE_IMAGE(&media->sprite), media->sprite.target,
                                    entries, 2);
  int first = 0;
  if (media->isNew || media->owned || media->lock) {
    if (count == 1 || count == 2) {
      count++;
      CopyOamEntry(&entries[2], &entries[1]);
      CopyOamEntry(&entries[1], &entries[0]);
      if (media->isNew) {
        entries[0].tile = FIRST_TILE(media->sprite) + MARK_TILE_NEW;
        entries[0].size = 1;
        entries[0].x = media->sprite.screenX - 8;
        entries[0].y = media->sprite.screenY - 20 +
                       gShelfMediaBob[media->sprite.timer / 4096 & 31];
      } else if (media->owned) {
        entries[0].tile = (media->lock << 2) + FIRST_TILE(media->sprite);
        entries[0].size = 2;
        entries[0].x = media->sprite.screenX - 16;
        entries[0].y = media->sprite.screenY - 16;
      } else {
        entries[0].tile = media->lock + (FIRST_TILE(media->sprite) + MARK_TILE_NEW);
        entries[0].size = 1;
        entries[0].x = media->sprite.screenX;
        entries[0].y = media->sprite.screenY - 2;
      }
      entries[0].palette = 0;
      entries[0].shape = 0;
      first = 1;
    }
  }
  if (!media->special && !media->unplayed) {
    if (media->bit6) {
      entries[first].palette -= 3;
      entries[first + 1].palette -= 3;
    }
    if (media->color != media->accentColor) {
      entries[first + 1].palette += media->color - 3;
      entries[first].palette += media->accentColor - 6;
    } else {
      entries[first + 1].palette += media->color - 3;
      switch (media->color) {
      case 0:
      case 1:
      case 3:
      case 6:
        entries[first].palette += 1;
        break;
      }
    }
  } else if (media->special) {
    entries[0].palette += (s8)media->unknown173;
  }
  SubmitSpriteOamEntries(SPRITE_IMAGE(&media->sprite), media->sprite.target, entries, count);
}
