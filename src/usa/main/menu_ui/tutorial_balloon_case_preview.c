#include "wwdiy/menu_ui.h"

extern unsigned char gTutorialBalloonVtable[];

void DestructDisplayContainerBase(MenuList *list);
void DestructDisplayContainer(MenuList *list);
void DestructSprite(MenuSprite *sprite);
void DestructImageBuffer(CanvasSurface *surface);
void FreeTextStringBuffer(MenuTextBuffer *text);
void ReleaseTutorialBalloon(TutorialBalloon *balloon);
void __cxa_vec_cleanup(void *array, int count, int size, void (*destruct)());
int IsCreationHeaderValid(const void *header);
int GetGamePreview(const void *game);
void CopyClampedBufferRange(CanvasSurface *surface, int offset, int source, int sourceOffset, int size);
void QueueCanvasToVram(CanvasSurface *surface, int target, int offset);
int IsBalloonMoving(TutorialBalloon *balloon);
int GetBalloonLeft(TutorialBalloon *balloon);
void ResetBalloonPen(TutorialBalloon *balloon);
void CenterSingleBalloonLine(TutorialBalloon *balloon);

/* CTutorialBalloon's destructor: frees what the balloon loaded, then
 * destroys the members, last to first. */
TutorialBalloon *DestructTutorialBalloon(TutorialBalloon *balloon) {
    balloon->list.vtable = gTutorialBalloonVtable;
    ReleaseTutorialBalloon(balloon);
    FreeTextStringBuffer(&balloon->text);
    __cxa_vec_cleanup(balloon->spritesF18, 3, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&balloon->groupE40);
    __cxa_vec_cleanup(balloon->pointerSprites, 2, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&balloon->pointer);
    DestructSprite(&balloon->sprite918);
    DestructSprite(&balloon->nextIcon);
    DestructSprite(&balloon->body);
    DestructDisplayContainer(&balloon->balloon);
    DestructSprite(&balloon->rightSpeaker);
    DestructSprite(&balloon->leftSpeaker);
    DestructDisplayContainer(&balloon->panel);
    DestructImageBuffer(&balloon->image150);
    DestructImageBuffer(&balloon->image128);
    DestructImageBuffer(&balloon->image);
    DestructImageBuffer(&balloon->blankImage);
    DestructDisplayContainerBase(&balloon->list);
    return balloon;
}

#define CASE_PREVIEW_BYTES 0xC00           /* CreationCase.image110, 12 x 8 tiles */
#define CASE_PREVIEW_VRAM 0x5400

/* Shows a game's preview picture on its case: copies it into image110 and
 * queues that for the case's BG. Nothing for no game or an invalid one. */
void ShowCasePreview(CreationCase *box, const void *game) {
    if (game != 0 && IsCreationHeaderValid(game) != 0) {
        int preview = GetGamePreview(game);
        CopyClampedBufferRange(&box->image110, 0, preview, 0, CASE_PREVIEW_BYTES);
        QueueCanvasToVram(&box->image110, box->layer, CASE_PREVIEW_VRAM);
    }
}

/* NitroSystem's character canvas methods, as MenuCharCanvasMethods, with the
 * arguments of clearArea. */
typedef struct BalloonCanvasMethods {
    void (*drawGlyph)(void);
    void (*clear)(SceneCharCanvas *canvas, int color);
    void (*clearArea)(SceneCharCanvas *canvas, int color, int x, int y, int width, int height);
} BalloonCanvasMethods;
#define BALLOON_BACKGROUND 14              /* canvas colour */

/* Starts the balloon's text again (a clear tag, or a new message): stops
 * the scrolling, clears the text area of the open balloon and puts the pen
 * at the start. */
void ResetBalloonText(TutorialBalloon *balloon) {
    BALLOON_BITS(balloon)->scrolling = 0;
    balloon->scrollFrames = 0;
    if (IsBalloonMoving(balloon) == 0 && balloon->width > 0) {
        int width = 8 * balloon->fullWidth - 16;
        int left = GetBalloonLeft(balloon);
        ((const BalloonCanvasMethods *)balloon->charCanvas.methods)
            ->clearArea(&balloon->charCanvas, BALLOON_BACKGROUND, left, 4, width, 24);
    }
    ResetBalloonPen(balloon);
    CenterSingleBalloonLine(balloon);
}
