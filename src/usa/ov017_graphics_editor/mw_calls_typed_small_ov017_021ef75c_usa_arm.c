/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshEditorControls ov017_021ef75c_usa_call
#define GetGlyphImage ov017_021f1290_usa_body
#define ClearEditorUndo ov017_021f34a4_usa_call
#define HideLockedEditorControls ov017_021f44c8_usa_call
#define GetZoomLevelIndex ov017_021f5e64_usa_body
#define GetOwnPiecePixels ov017_021f5f54_usa_body
#define ResumeObjectMenu ov017_021f75cc_usa_call
#define ShowModeIcon ov017_021f76b4_usa_call
#define FinishArtCopy ov017_021f8c04_usa_call
#define ShowAnimationCost ov017_021f8e78_usa_call
#define ShowImportSourceName ov017_021f9df0_usa_call
#define ShowAnimationCopyCost ov017_021fa66c_usa_call
#define ClampShort_021faa54 ov017_021faa54_usa_call
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define JumpObjectMotionToEnd target_0200e360
#define SetMotionReverse target_0200ee2c
#define UpdateAnimationCostDisplay target_021ff0c4
#define gGraphicsObjectExisted target_021a2c68
#define PlaySoundEffect target_02005ba4
#define RefreshGraphicsCanvasControls target_021ef030
#define ShowGraphicsMainModeControls target_021ef5c4
#define ClampCanvasScrollAndUpdateArrows target_021f180c
#define IsGraphicsEditLocked target_021f5f7c
#define SetUpObjectMenuScene target_021f76dc
#define ResetObjectFrameEditor target_021f8b90
#define ShowSourceObjectNameLabel target_021fe008
/* NAMES END */
#include "wwdiy/graphics_editor.h"

/* Own patterns are 16 x 16 pixels at 4 bpp, own stamps 64 x 64; both files
 * start with a word before the first picture. */
#define PATTERN_BYTES 0x80
#define STAMP_BYTES 0x800
#define PIECE_FILE_HEADER 4

extern int gGraphicsObjectExisted;
void PlaySoundEffect(GraphicsSound *player, int sound);
void SetSpriteAnimationIndex(unsigned char *image, int animation);
void JumpObjectMotionToEnd(GraphicsWidget *widget);
void SetControlVisibility(void *control, int visible);
void SetMotionReverse(void *control, int reverse);
void RefreshGraphicsCanvasControls(GraphicsEditor *editor);
void ShowGraphicsMainModeControls(GraphicsEditor *editor);
void ClampCanvasScrollAndUpdateArrows(GraphicsEditor *editor);
int IsGraphicsEditLocked(GraphicsEditor *editor);
void SetUpObjectMenuScene(GraphicsObjectMenu *menu);
void ResetObjectFrameEditor(GraphicsObjectMenu *menu);
void ShowSourceObjectNameLabel(GraphicsObjectMenu *menu);
void UpdateAnimationCostDisplay(GraphicsObjectMenu *menu, int y, int place, int slot, int copy);

/* ---- The paint screen --------------------------------------------------------- */

/* Shows the controls for what is edited, the picture or a piece of its own
 * (a pattern or stamp), and the scroll arrows it needs. */
void RefreshEditorControls(GraphicsEditor *editor)
{
    if (editor->subEdit)
        ShowGraphicsMainModeControls(editor);
    else
        RefreshGraphicsCanvasControls(editor);
    ClampCanvasScrollAndUpdateArrows(editor);
}

/* The parts of an NNSG2dFont the next function reads. */
typedef struct FontGlyphs {
    unsigned char cellWidth;
    unsigned char cellHeight;
    unsigned short cellSize;       /* bytes of a glyph */
    unsigned char pad4[4];
    unsigned char images[1];       /* 0x8 */
} FontGlyphs;
typedef struct FontInformation {
    unsigned char pad0[8];
    FontGlyphs *glyphs;            /* 0x8 */
} FontInformation;
typedef struct Font {
    FontInformation *information;
} Font;

/* The bitmap of glyph `glyph` of a font. */
unsigned char *GetGlyphImage(Font *font, int glyph)
{
    return font->information->glyphs->images + glyph * font->information->glyphs->cellSize;
}

/* Animation of the undo button while it has nothing to undo or redo. */
#define UNDO_ICON_NOTHING 211

/* The canvas has another picture, after a cel was added, imported or
 * deleted, for instance: there is nothing to undo or redo. */
void ClearEditorUndo(GraphicsEditor *editor)
{
    SetSpriteAnimationIndex(editor->buttons[BUTTON_UNDO].image, UNDO_ICON_NOTHING);
    editor->undoAvailable = 0;
    editor->undoDone = 0;
}

/* Hides everything that would change the picture while it is locked: the
 * tools, the colours, undo, the buttons for cels and the tool panel. */
void HideLockedEditorControls(GraphicsEditor *editor)
{
    if (IsGraphicsEditLocked(editor)) {
        SetControlVisibility(&editor->toolGroup, 0);
        SetControlVisibility(&editor->colorGroup, 0);
        SetControlVisibility(&editor->buttons[BUTTON_UNDO], 0);
        SetControlVisibility(&editor->buttons[19], 0);
        SetControlVisibility(&editor->buttons[20], 0);
        SetControlVisibility(&editor->buttons[21], 0);
        SetControlVisibility(&editor->buttons[5], 0);
        SetControlVisibility(&editor->frameWidgets[FRAME_ADD_BUTTON], 0);
        SetControlVisibility(&editor->frameWidgets[FRAME_DELETE_BUTTON], 0);
        SetControlVisibility(&editor->frameWidgets[7], 0);
        SetControlVisibility(&editor->frameWidgets[FRAME_PLAY_BUTTON], 0);
        SetControlVisibility(&editor->colorMark, 0);
        SetSpriteAnimationIndex(editor->toolPanel[0].image, -1);
        SetControlVisibility(&editor->toolPanel[5], 0);
        SetControlVisibility(&editor->toolPanel[3], 0);
        SetControlVisibility(&editor->toolPanel[4], 0);
        SetControlVisibility(&editor->toolPanel[6], 0);
    }
}

/* The zoom as an index, 0-4 for 1, 2, 4, 8 and 16 times. */
int GetZoomLevelIndex(GraphicsEditor *editor)
{
    switch (editor->zoom) {
    case 2:
        return 1;
    case 4:
        return 2;
    case 8:
        return 3;
    case 16:
        return 4;
    default:
        return 0;
    }
}

/* The pixels of the player's own pattern or stamp `item`, the one of the
 * two a piece edit is for. */
int GetOwnPiecePixels(GraphicsEditor *editor, int item)
{
    int pieces;

    if (editor->subEditLarge)
        pieces = (int)editor->stampData + item * STAMP_BYTES;
    else
        pieces = (int)editor->patternData + item * PATTERN_BYTES;
    return pieces + PIECE_FILE_HEADER;
}

/* ---- The object screen ---------------------------------------------------------- */

/* Vtable slot 13, back from the paint screen: sets the screen up again; the
 * object exists now. The object's name is in place at once. */
void ResumeObjectMenu(GraphicsObjectMenu *menu)
{
    gGraphicsObjectExisted = 1;
    SetUpObjectMenuScene(menu);
    JumpObjectMotionToEnd(&menu->slideWidgets[OBJECT_NAME_LABEL - 1]);
    JumpObjectMotionToEnd(&menu->slideWidgets[OBJECT_NAME_LABEL]);
}

/* Vtable slot 17: modeIcon comes back to its place (slot 16 moves it 72
 * pixels to the left). */
void ShowModeIcon(GraphicsObjectMenu *menu)
{
    SetMotionReverse(&menu->modeIcon, 1);
    menu->overlayShown = 0;
}

/* An art was copied or imported: back to the object's screen, with a
 * sound. */
void FinishArtCopy(GraphicsObjectMenu *menu)
{
    ResetObjectFrameEditor(menu);
    PlaySoundEffect(&menu->soundEffects, 35);
}

/* Shows the cost of the chosen animation: its cels and object points. */
void ShowAnimationCost(GraphicsObjectMenu *menu)
{
    UpdateAnimationCostDisplay(menu, 0, 0, 1, 0);
}

/* Shows the name of the object to import from; its label slides in. */
void ShowImportSourceName(GraphicsObjectMenu *menu)
{
    ShowSourceObjectNameLabel(menu);
    SetMotionReverse(&menu->sourceNameList, 1);
}

/* Shows what the copy being made will cost, 20 pixels lower. */
void ShowAnimationCopyCost(GraphicsObjectMenu *menu)
{
    UpdateAnimationCostDisplay(menu, 20, 0, 1, 1);
}

/* Clamps *value to [min, max]. */
void ClampShort_021faa54(short *value, int min, int max)
{
    if (*value < min)
        *value = min;
    if (*value > max)
        *value = max;
}
