/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReturnToObjectNameEditor ov017_021fbe1c_usa_call
#define ShowArtNameScreen ov017_021fd698_usa_call
#define LoadImportObjectScreen ov017_021fe200_usa_call
#define LoadObjectNameScreen ov017_021fe24c_usa_call
#define LoadArtNameScreen ov017_021fe2b8_usa_call
#define ShowObjectArtScreen ov017_021fe400_usa_call
#define SlideInImportSourceName ov017_021fe98c_usa_call
#define SlideObjectNameLabel ov017_021fefa4_usa_body
#define HideLockedArtButtons ov017_021ff690_usa_call
#define SetControlVisibility target_0200ea20
#define FillTilemapRange target_02008e20
#define gGraphicsMenuObject target_021a2c64
#define gGraphicsObjectExisted target_021a2c68
#define gObjectMenuDirectory target_02206ca4
#define SetRomDirectory target_0200136c
#define LoadScreenTilemap target_02009380
#define MapTitleTextToMainBg2 target_02038c68
#define gSubBg3 target_021a0b5c
#define JumpObjectMotionToForwardEnd target_0200e4a4
#define SetMotionReverse target_0200ee2c
#define MoveDisplayObjectTo target_0200f084
#define IsObjectAnimationEditLocked target_021ff7f0
#define gMessageBank target_021a2760
#define gImportObjectScreenFile target_02206db8
#define gObjectNameScreenFile target_02206dc4
#define gArtNameScreenFile target_02206dd4
#define SetSpriteAnimationIndex target_0200aa2c
#define GetMessageString target_0200c3cc
#define PlaceDisplayObject target_0200ef44
#define SetEntryAnimation target_02011960
#define SetHelpText target_020176c4
#define SetUpObjectNameEditor target_021fbd7c
#define ShowFramePromptText_021fdc40 target_021fdc40
#define UpdateObjectMenuButtons target_021fe5a8
#define SetFrameEditorAnimation target_021fefd0
#define IsObjectEditLocked target_021ff7a4
/* NAMES END */
#include "wwdiy/graphics_editor.h"
#include "wwdiy/scene.h"

/* Help texts of the object screen, message bank 0x11. */
#define HELP_NAME_ART 0x110005  /* "All art needs to be named as well. ..." */

extern unsigned char gMessageBank[];
extern int gGraphicsMenuObject, gGraphicsObjectExisted;
extern const char gObjectMenuDirectory[];   /* "Menu/GTO" */
extern const char gImportObjectScreenFile[];   /* "GTOE2.NSCR" */
extern const char gObjectNameScreenFile[];   /* "GTOEName0.NSCR" */
extern const char gArtNameScreenFile[];   /* "GTOEName1.NSCR" */
extern BgLayer gSubBg3;        /* sub BG3 */

void SetRomDirectory(const char *directory);
void FillTilemapRange(BgLayer *layer, int cell);
void LoadScreenTilemap(BgLayer *layer, const char *file, int offset, int compressed);
void SetSpriteAnimationIndex(unsigned char *image, int animation);
const char *GetMessageString(void *bank, int message);
void JumpObjectMotionToForwardEnd(void *control);
void SetControlVisibility(void *control, int visible);
void SetMotionReverse(void *control, int reverse);
void PlaceDisplayObject(void *control, int x, int y);
void MoveDisplayObjectTo(void *control, int x, int y, int frames, int curve);
void SetEntryAnimation(GraphicsWidget *widget, int state, int animation);
void SetHelpText(void *helpText, const char *text);
void MapTitleTextToMainBg2(GraphicsObjectMenu *menu);
void SetUpObjectNameEditor(GraphicsObjectMenu *menu);
void ShowFramePromptText_021fdc40(GraphicsObjectMenu *menu);
void target_021fe2b8(GraphicsObjectMenu *menu);
void UpdateObjectMenuButtons(GraphicsObjectMenu *menu);
void SetFrameEditorAnimation(GraphicsObjectMenu *menu, int place, int slot);
void target_021ff690(GraphicsObjectMenu *menu);
int IsObjectEditLocked(GraphicsObjectMenu *menu, int object);
int IsObjectAnimationEditLocked(GraphicsObjectMenu *menu, int object, int animation);

/* Slides of 8 frames that slow down at the end (MOTION_CURVE_EASE_OUT). */
#define SLIDE_FRAMES 8
#define SLIDE_CURVE 4

/* Animation of the speed icon on the name screens: probably empty. */
#define SPEED_ICON_NONE 162

/* Back from the choice of a size to the object's name; the keyboard's OK
 * button slides in again. */
void ReturnToObjectNameEditor(GraphicsObjectMenu *menu)
{
    SetUpObjectNameEditor(menu);
    JumpObjectMotionToForwardEnd(&menu->nameEditor.buttons[1]);
    SetMotionReverse(&menu->nameEditor.buttons[1], 1);
}

/* Shows the screen that names an art (an animation of the object): the
 * keyboard instead of the object screen's buttons and lists. A new object has
 * no art yet, so the tile counter and the animation player stay hidden and
 * its size icon is shown. ShowObjectNameScreen is the same for
 * the object's name. */
void ShowArtNameScreen(GraphicsObjectMenu *menu)
{
    ShowFramePromptText_021fdc40(menu);
    target_021fe2b8(menu);
    SetFrameEditorAnimation(menu, 1, 0);
    SetSpriteAnimationIndex(menu->previewSpeedIcon.image, SPEED_ICON_NONE);
    SetControlVisibility(&menu->nameEditor, 1);
    SetControlVisibility(&menu->menuList, 0);
    SetControlVisibility(&menu->animationList, 0);
    SetControlVisibility(&menu->objectList, 0);
    SetControlVisibility(&menu->resizePanel, 0);
    SetControlVisibility(&menu->sizePickerList, 0);
    SetControlVisibility(&menu->sourceNameList, 0);
    SetControlVisibility(&menu->framePanel, 1);
    SetControlVisibility(&menu->costList, 1);
    SetControlVisibility(&menu->digitList, gGraphicsObjectExisted != 0);
    SetControlVisibility(&menu->previewList, gGraphicsObjectExisted != 0);
    SetControlVisibility(&menu->listC3B8, 0);
    SetControlVisibility(&menu->sizeIconList, gGraphicsObjectExisted == 0);
    SetHelpText(menu->helpText, GetMessageString(gMessageBank, HELP_NAME_ART));
}

/* Touch screen background for choosing the object to import from. */
void LoadImportObjectScreen(GraphicsObjectMenu *menu)
{
    SetRomDirectory(gObjectMenuDirectory);
    LoadScreenTilemap(gBgLayers, gImportObjectScreenFile, 0, 0);
    FillTilemapRange(&gMainBg3, 0);
    MapTitleTextToMainBg2(menu);
}

/* Backgrounds of the object's name screen; the top screen is cleared. */
void LoadObjectNameScreen(GraphicsObjectMenu *menu)
{
    SetRomDirectory(gObjectMenuDirectory);
    LoadScreenTilemap(gBgLayers, gObjectNameScreenFile, 0, 0);
    FillTilemapRange(&gMainBg3, 0);
    FillTilemapRange(&gSubBg0, 0);
    FillTilemapRange(&gSubBg3, 0);
    MapTitleTextToMainBg2(menu);
}

/* The same for the art's name screen. */
void LoadArtNameScreen(GraphicsObjectMenu *menu)
{
    SetRomDirectory(gObjectMenuDirectory);
    LoadScreenTilemap(gBgLayers, gArtNameScreenFile, 0, 0);
    FillTilemapRange(&gMainBg3, 0);
    FillTilemapRange(&gSubBg0, 0);
    FillTilemapRange(&gSubBg3, 0);
    MapTitleTextToMainBg2(menu);
}

/* Shows the object screen itself: the object's four animations slide in,
 * the buttons are set for the chosen one, and the edit button is greyed
 * when it is locked. */
void ShowObjectArtScreen(GraphicsObjectMenu *menu)
{
    SetControlVisibility(&menu->nameEditor, 0);
    SetControlVisibility(&menu->menuList, 1);
    SetControlVisibility(&menu->animationList, 1);
    MoveDisplayObjectTo(&menu->animationList, 0, 0, SLIDE_FRAMES, SLIDE_CURVE);
    SetControlVisibility(&menu->objectList, 0);
    SetControlVisibility(&menu->resizePanel, 0);
    SetControlVisibility(&menu->sizePickerList, 0);
    SetControlVisibility(&menu->slidePanel, 1);
    SetControlVisibility(&menu->modeIconList, 1);
    SetControlVisibility(&menu->sourceNameList, 1);
    SetControlVisibility(&menu->digitList, 1);
    SetControlVisibility(&menu->listC3B8, 0);
    SetControlVisibility(&menu->sizeIconList, 0);
    SetEntryAnimation(&menu->menuButtons[MENU_BUTTON_EDIT],
                    IsObjectAnimationEditLocked(menu, gGraphicsMenuObject, menu->animation), 0);
    SetControlVisibility(&menu->menuButtons[MENU_BUTTON_CREATE], 1);
    SetControlVisibility(&menu->menuButtons[MENU_BUTTON_COPY], 1);
    SetControlVisibility(&menu->menuButtons[MENU_BUTTON_DELETE], 1);
    SetControlVisibility(&menu->menuButtons[MENU_BUTTON_RENAME], 1);
    SetControlVisibility(&menu->menuButtons[MENU_BUTTON_COPY_FROM_OBJECT], 1);
    SetControlVisibility(&menu->menuButtons[MENU_BUTTON_OK], 0);
    SetControlVisibility(&menu->menuButtons[MENU_BUTTON_CANCEL], 0);
    SetControlVisibility(&menu->menuButtons[MENU_BUTTON_BACK], 0);
    UpdateObjectMenuButtons(menu);
    target_021ff690(menu);
}

/* Slides the name of the object to import from in, from 72 pixels to the
 * right. */
void SlideInImportSourceName(GraphicsObjectMenu *menu)
{
    PlaceDisplayObject(&menu->sourceNameList, 0, 0);
    MoveDisplayObjectTo(&menu->sourceNameList, 72, 0, SLIDE_FRAMES, SLIDE_CURVE);
    JumpObjectMotionToForwardEnd(&menu->sourceNameList);
    SetMotionReverse(&menu->sourceNameList, 1);
}

/* Slides the label with the object's name (slideWidgets[1] and [2]) in or
 * out. */
void SlideObjectNameLabel(GraphicsObjectMenu *menu, unsigned char shown)
{
    menu->slideWidgets[OBJECT_NAME_LABEL - 1].active = shown;
    menu->slideWidgets[OBJECT_NAME_LABEL].active = shown;
}

/* Hides the buttons that change the art (create, copy, delete, rename,
 * import) while the object or the animation is locked. */
void HideLockedArtButtons(GraphicsObjectMenu *menu)
{
    if (IsObjectEditLocked(menu, gGraphicsMenuObject) || IsObjectAnimationEditLocked(menu, gGraphicsMenuObject, menu->animation)) {
        SetControlVisibility(&menu->menuButtons[MENU_BUTTON_CREATE], 0);
        SetControlVisibility(&menu->menuButtons[MENU_BUTTON_COPY], 0);
        SetControlVisibility(&menu->menuButtons[MENU_BUTTON_DELETE], 0);
        SetControlVisibility(&menu->menuButtons[MENU_BUTTON_RENAME], 0);
        SetControlVisibility(&menu->menuButtons[MENU_BUTTON_COPY_FROM_OBJECT], 0);
    }
}
