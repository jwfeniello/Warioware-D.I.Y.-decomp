/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowEventPicture main_0204f318_usa_tables
#define LoadScreenTilemap target_02009380
#define SetRomDirectory target_0200136c
#define gEventStageFiles target_020b86a8
#define FillTilemapRange target_02008e20
#define FillTileGrid target_020095d4
#define gSubBg1 target_021a0b34
#define gBgLayers target_021a0ad0
/* NAMES END */
#include "wwdiy/event_script.h"

/* A picture of the stage (data_020b86c0): its files, and its palette or -1
 * when the caller chooses one for the whole screen. */
typedef struct StagePicture {
    int characters;
    int tilemap;
    short palette;
    short padA;
} StagePicture;
#define CALLERS_PALETTE (-1)

/* The stage's tilemap files: the empty stage of the main screen (EventB),
 * the frame the pictures go in (Event01) and the empty sub screen (EventT). */
extern int gEventStageFiles;
extern int target_020b86c4;        /* StagePicture.tilemap of picture 1 */
extern int target_020b86c8;        /* StagePicture.palette of picture 1 */
extern int target_020c2ce8;        /* "Menu/EP" */
#define STAGE_FILE(i) (*(int *)((unsigned char *)&gEventStageFiles + (i) * 4))
void SetRomDirectory(int *);
void FillTilemapRange(BgLayer *, unsigned short);
void LoadScreenTilemap(BgLayer *, int, int, int);
void FillTileGrid(BgLayer *, int palette);

/* Shows picture 1 or 2 (EVENT_STAGE_PICTURES) on the background of one
 * screen of the tutorial stage, in palette `palette` if the picture has
 * none of its own; any other number empties the stage again. Run by
 * message tag 21 (sub screen) and SCRIPT_OP_STAGE_PICTURE. */
void ShowEventPicture(EventScene *scene, unsigned int subScreen, unsigned char picture, unsigned char palette) {
    BgLayer *pictureLayer;
    int file;
    BgLayer *stageLayer;
    int offset;

    SetRomDirectory(&target_020c2ce8);
    if (subScreen != 0) {
        pictureLayer = &gSubBg1;
        stageLayer = &gSubBg0;
    } else {
        pictureLayer = &gMainBg3;
        stageLayer = gBgLayers;
    }
    if ((picture == 0) || ((unsigned int)picture > EVENT_STAGE_PICTURES)) {
        FillTilemapRange(pictureLayer, 0U);
        if (subScreen != 0) {
            file = STAGE_FILE(2);
        } else {
            file = STAGE_FILE(0);
        }
        LoadScreenTilemap(stageLayer, file, 0, 0);
        return;
    }
    LoadScreenTilemap(stageLayer, STAGE_FILE(1), 0, 0);
    SetRomDirectory(&target_020c2ce8);
    offset = (picture - 1) * sizeof(StagePicture);
    LoadScreenTilemap(pictureLayer, *(int *)((unsigned char *)&target_020b86c4 + offset), 0, 0);
    if (*(short *)((unsigned char *)&target_020b86c8 + offset) != CALLERS_PALETTE) {
        return;
    }
    FillTileGrid(pictureLayer, (int)palette);
}
