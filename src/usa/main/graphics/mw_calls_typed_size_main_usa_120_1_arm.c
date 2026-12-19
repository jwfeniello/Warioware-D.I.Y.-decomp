/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FinishSpriteImageAnimation main_0200ac00_usa_typed
#define AddTilemapPalette main_02009718_usa_typed
#define SetTilemapPalette main_020095d4_usa_typed
#define NNS_G2dGetAnimSequenceByIdx target_02088374
#define NNS_G2dTickCellAnimation target_02089b1c
#define SetTilemapCellPalette target_0200952c
#define AddTilemapCellPalette target_020096dc
/* NAMES END */
#include "wwdiy/widget.h"

/* A sequence of a NitroSystem cell animation bank: its frames, 8 bytes each. */
typedef struct AnimFrame {
    void *content;
    unsigned short length;                 /* 0x04 in frames */
    unsigned short pad6;
} AnimFrame;
typedef struct AnimSequence {
    unsigned short frameCount;
    unsigned char pad2[0xC - 0x2];
    AnimFrame *frames;                     /* 0x0C */
} AnimSequence;

AnimSequence *NNS_G2dGetAnimSequenceByIdx(const void *animations, unsigned int index);
void NNS_G2dTickCellAnimation(void *animation, int ticks);
void SetTilemapCellPalette(Tilemap *map, unsigned int x, unsigned int y, int palette);
void AddTilemapCellPalette(Tilemap *map, unsigned int x, unsigned int y, int palette);

/* Moves an image's cell animation on by the length of its whole sequence,
 * that is to its end. */
void FinishSpriteImageAnimation(SpriteImage *image) {
    AnimSequence *sequence =
        NNS_G2dGetAnimSequenceByIdx(image->animations, (unsigned short)image->sequence);
    int total = 0;
    unsigned int i;

    for (i = 0; i < sequence->frameCount; ++i) {
        int length = sequence->frames[i].length;
        total += length;
    }
    if (image->animations != 0) {
        NNS_G2dTickCellAnimation(image->animation, total << 12);
    }
}

/* Adds `palette` to the palette number of every cell of a map. */
void AddTilemapPalette(Tilemap *map, int palette) {
    unsigned int y;
    unsigned int x;

    for (y = 0; y < map->height; ++y) {
        for (x = 0; x < map->width; ++x) {
            AddTilemapCellPalette(map, x, y, palette);
        }
    }
}

/* Gives every cell of a map the palette number `palette`. */
void SetTilemapPalette(Tilemap *map, int palette) {
    unsigned int y;
    unsigned int x;

    for (y = 0; y < map->height; ++y) {
        for (x = 0; x < map->width; ++x) {
            SetTilemapCellPalette(map, x, y, palette);
        }
    }
}
