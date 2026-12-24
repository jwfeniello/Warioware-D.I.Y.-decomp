#include "wwdiy/music_editor.h"
#include "wwdiy/scene.h"
typedef unsigned char u8;
typedef unsigned short u16;

extern "C" {
extern MusicSong *gMusicEditSong;
extern int gMusicEditPatternIndex, gMusicEditTrack;
u16 *GetTilemapCellAddress(BgLayer *, int x, int y);
unsigned GetTilemapCell(MusicImage *, unsigned x, unsigned y);
}

/* What a column of the grid shows. */
#define COLUMN_FULL 0    /* no more notes fit into the step */
#define COLUMN_DRAWN 1   /* the step being drawn */
#define COLUMN_FREE 2
#define COLUMN_KINDS 3
#define GRID_ROWS 19
#define GRID_TILES 8     /* images[8]: the tiles by kind */

/* Redraws the background tiles of the 16 visible steps of the score. With
 * the draw tool each step is full (a melodic step has a note; a rhythm step
 * has a hit in drum rows 0 and 3, which means all four, as the hits are packed
 * into the lowest rows), free, or the one being drawn; with the other tools
 * all are free. Two steps are three tiles wide, so a pair is drawn as three
 * columns of tiles: the edge to the step before, the edge between the two and
 * the right one. */
extern "C" void DrawScoreGridTiles(NoteEditor *editor) {
    int kinds[NOTE_EDITOR_VISIBLE_STEPS];
    int before = 0;
    for (int i = 0; i < NOTE_EDITOR_VISIBLE_STEPS; i++)
        kinds[i] = COLUMN_FREE;
    MusicPattern *pattern = &gMusicEditSong->patterns[gMusicEditPatternIndex];
    switch (editor->toolGroup.selected) {
    case NOTE_TOOL_DRAW:
        if (gMusicEditTrack != MUSIC_RHYTHM_TRACK) {
            for (int i = 0; i < NOTE_EDITOR_VISIBLE_STEPS; i++) {
                if (editor->drawStep == editor->firstVisibleStep + i)
                    kinds[i] = COLUMN_DRAWN;
                else if (pattern->notes[gMusicEditTrack][editor->firstVisibleStep + i] == MUSIC_NO_NOTE)
                    kinds[i] = COLUMN_FREE;
                else
                    kinds[i] = COLUMN_FULL;
            }
        } else {
            for (int i = 0; i < NOTE_EDITOR_VISIBLE_STEPS; i++) {
                if (editor->drawStep == editor->firstVisibleStep + i)
                    kinds[i] = COLUMN_DRAWN;
                else if (pattern->drums[MUSIC_DRUM_ROWS - 1][editor->firstVisibleStep + i] == MUSIC_NO_NOTE ||
                         pattern->drums[0][editor->firstVisibleStep + i] == MUSIC_NO_NOTE)
                    kinds[i] = COLUMN_FREE;
                else
                    kinds[i] = COLUMN_FULL;
            }
        }
        break;
    case NOTE_TOOL_SELECT:
        break;
    }

    u16 *column = GetTilemapCellAddress(gBgLayers, 3, 1);
    int stride = gBgLayers[0].width;
    for (int i = 0; i < NOTE_EDITOR_VISIBLE_STEPS / 2; i++) {
        int step = editor->firstVisibleStep + 2 * i;
        int kind, left, middle, right;
        if (step == editor->drawStep) {
            kind = COLUMN_DRAWN;
            left = before + COLUMN_DRAWN * COLUMN_KINDS;
        } else {
            kind = kinds[i * 2];
            left = before + kind * COLUMN_KINDS;
        }
        int row = kind * COLUMN_KINDS;
        if (step + 1 == editor->drawStep) {
            middle = row + COLUMN_DRAWN;
            right = COLUMN_DRAWN;
        } else {
            middle = row + kinds[i * 2 + 1];
            right = kinds[i * 2 + 1];
        }
        u16 leftTile = GetTilemapCell(&editor->images[GRID_TILES], 0, left);
        u16 middleTile = GetTilemapCell(&editor->images[GRID_TILES], 1, middle);
        u16 rightTile = GetTilemapCell(&editor->images[GRID_TILES], 2, right);
        u16 *cell = column;
        for (int y = 0; y < GRID_ROWS; y++) {
            cell[0] = leftTile;
            cell[1] = middleTile;
            cell[2] = rightTile;
            cell += stride;
        }
        column += 3;
        before = right;
    }
}
