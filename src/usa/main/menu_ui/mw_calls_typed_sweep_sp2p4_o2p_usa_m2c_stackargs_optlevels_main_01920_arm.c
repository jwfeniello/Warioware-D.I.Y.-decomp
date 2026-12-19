/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitTutorialBalloonCanvases main_0204436c_usa_m2c_stackargs_sweep_sp2p4_natural_o2p
#define AddDisplayChild target_02010eb0
#define LoadCanvasCharFile target_01ff863c
#define InitCanvasSurface target_01ff82f0
#define FillCanvas target_01ff8398
#define str_Menu_Misc_020c21b0 target_020c21b0
#define str_Teacher_NCGR target_020c21f8
#define str_TeacherW_NCGR target_020c2208
#define GetSpriteTileNumber target_0200aa84
#define CopyClampedBufferRange target_01ff8488
#define SetRomDirectory target_0200136c
#define NNS_G2dTextCanvasInit target_0203734c
#define NNS_G2dCharCanvasInitForOBJ1D target_0208b0c4
#define gFont target_021a0a38
/* NAMES END */
#include "wwdiy/menu_ui.h"

extern int str_Menu_Misc_020c21b0;        /* Menu/Misc */
extern int str_Teacher_NCGR;        /* Teacher.NCGR: Penny */
extern int str_TeacherW_NCGR;        /* TeacherW.NCGR: Wario */
int LoadCanvasCharFile(CanvasSurface *, int *file, int, int);
int GetSpriteTileNumber(void *image);
void InitCanvasSurface(CanvasSurface *, int width, unsigned int height);
void FillCanvas(CanvasSurface *, int color);
void CopyClampedBufferRange(CanvasSurface *, int, int source, int, int size);
void SetRomDirectory(int *);
void AddDisplayChild(void *list, void *control);
void NNS_G2dTextCanvasInit(SceneTextCanvas *, SceneCharCanvas *, void *font, int, int);
void NNS_G2dCharCanvasInitForOBJ1D(SceneCharCanvas *, int characters, int, int, int);

#define BALLOON_ROWS 4
#define BALLOON_IMAGE_BYTES (BALLOON_MAX_WIDTH * BALLOON_ROWS * 32)

/* Second part of the tutorial balloon's set-up (after SetUpTutorialBalloon):
 * builds the tree of controls (menu_ui.h), copies the empty balloon from
 * the body's tiles to blankImage, loads the other two pictures and points
 * the text canvas at the body's tiles on the sub screen. */
void InitTutorialBalloonCanvases(TutorialBalloon *balloon) {
    int size;
    int offset;
    int i;
    int j;

    SetRomDirectory(&str_Menu_Misc_020c21b0);
    AddDisplayChild(&balloon->panel, &balloon->leftSpeaker);
    AddDisplayChild(&balloon->panel, &balloon->rightSpeaker);
    AddDisplayChild(&balloon->panel, &balloon->balloon);
    AddDisplayChild(&balloon->balloon, &balloon->body);
    AddDisplayChild(&balloon->balloon, &balloon->nextIcon);
    AddDisplayChild(&balloon->balloon, &balloon->sprite918);
    AddDisplayChild(&balloon->balloon, &balloon->pointer);
    j = 0;
    do {
        AddDisplayChild(&balloon->pointer, (void *)((j * sizeof(MenuSprite)) + (int)balloon->pointerSprites));
        j += 1;
    } while (j < 2);
    i = 0;
    do {
        AddDisplayChild(&balloon->groupE40, (void *)((i * sizeof(MenuSprite)) + (int)balloon->spritesF18));
        i += 1;
    } while (i < 3);
    AddDisplayChild(balloon, &balloon->panel);
    AddDisplayChild(balloon, &balloon->groupE40);
    offset = GetSpriteTileNumber(balloon->body.image) << 7;
    balloon->subTiles = (unsigned char *)(offset + SCENE_SUB_OBJ_VRAM);
    balloon->mainTiles = (unsigned char *)(offset + SCENE_MAIN_OBJ_VRAM);
    InitCanvasSurface(&balloon->blankImage, BALLOON_MAX_WIDTH, BALLOON_ROWS);
    FillCanvas(&balloon->blankImage, 0);
    size = BALLOON_IMAGE_BYTES;
    CopyClampedBufferRange(&balloon->blankImage, 0, (int)balloon->mainTiles, 0, size);
    InitCanvasSurface(&balloon->image, BALLOON_MAX_WIDTH, BALLOON_ROWS);
    FillCanvas(&balloon->image, 0);
    LoadCanvasCharFile(&balloon->image128, &str_Teacher_NCGR, 0, 0);
    LoadCanvasCharFile(&balloon->image150, &str_TeacherW_NCGR, 0, 0);
    size = MENU_CHAR_COLORMODE_16;
    NNS_G2dCharCanvasInitForOBJ1D(&balloon->charCanvas, (int)balloon->subTiles, BALLOON_MAX_WIDTH, BALLOON_ROWS, size);
    size = 1;
    NNS_G2dTextCanvasInit(&balloon->textCanvas, &balloon->charCanvas, &gFont, 0, size);
}
