#include "wwdiy/menu_ui.h"

extern "C" {
int GetSpriteTileNumber(unsigned char *image);
void UploadSpriteTilesToVram(int target, unsigned char *pixels, int offset, int size, int extra);
}

#define SPEAKER_TARGET 40       /* 0x28: the sub engine's sprite tiles */
#define SPEAKER_IMAGE_SIZE 640  /* 20 tiles of 32 bytes */
#define TILE_NUMBER_SHIFT 7     /* a sprite's tile number counts 128 bytes */

/* An offset in sprite tile memory. An enum type of its own keeps the local
 * a variable that is computed where it stands, as in the original; an int
 * is moved into the call. */
enum TileOffset { TILE_OFFSET_MAX = 0x7fffffff };

/* Shows picture `frame` (mouth open or closed, two faces) of a speaker of
 * the tutorial balloon, 0 left or 1 right: queues its 20 tiles from the
 * speaker's image to the characters of its sprite in sub OBJ VRAM. */
extern "C" void UploadSpriteFrame(TutorialBalloon *balloon, int speaker, int frame) {
  int tile;
  unsigned char *pixels;
  if (speaker == 0) {
    tile = GetSpriteTileNumber(balloon->leftSpeaker.image);
    pixels = balloon->image128.pixels;
  } else {
    tile = GetSpriteTileNumber(balloon->rightSpeaker.image);
    pixels = balloon->image150.pixels;
  }
  TileOffset offset = (TileOffset)(tile << TILE_NUMBER_SHIFT);
  UploadSpriteTilesToVram(SPEAKER_TARGET, pixels + frame * SPEAKER_IMAGE_SIZE, offset, SPEAKER_IMAGE_SIZE, 0);
}
