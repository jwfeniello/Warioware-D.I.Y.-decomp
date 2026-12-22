/* Routines of src/usa/main/menu_ui that other sources call.
 *
 * Declared here once for the sources that call them. Each name maps to its
 * link name through the source's NAMES block (data/link_names.tsv,
 * scripts/src_layout.py); the comment after a declaration is its address.
 * The types are plain C types: a source that sees one of these through a
 * type of its own (a struct view) keeps its own declaration. src/README.md
 * explains these headers.
 *
 * C and C++ compatible. */
#ifndef WWDIY_DECLS_MAIN_MENU_UI_H
#define WWDIY_DECLS_MAIN_MENU_UI_H
#include "wwdiy/types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Routines, by address. */
void CancelPromptWindow(void *scene); /* 0x020387d4 */
void SetLargePromptLayoutMessage(void *scene, int message, void *tiles, int firstTile); /* 0x02038ab8 */
void DrawPromptTextLayer(void *, void *, s32); /* 0x02038ca0 */
void SlideBarTextLayer(void *); /* 0x02038d8c */
void DrawNextMessageGlyph(...); /* 0x02039198 */
void ShowBarTextThenDefault(void *scene, s32 text); /* 0x02039814 */
void SlideHelpTextIn(void *scene); /* 0x02039834 */
void SlideHelpTextOut(void *scene); /* 0x0203984c */
void ReturnMessageBar(void *scene); /* 0x02039864 */
void StartWidgetHop(void *); /* 0x02039948 */
void LoadShopkeeperPicture(void *sprite, s32 index); /* 0x020399c8 */
void DrawRemappedSpriteText(void *sprite, void *font, s32 text, s32 destination, s32 color, s32 remap); /* 0x02039bd8 */
void IncrementCounter(...); /* 0x02039d4c */
int IsSaveFlag2ClearOrEditLocked(void); /* 0x02039dbc */
s32 IsSaveFlag2Clear(void); /* 0x02039df4 */
int DestructSavingWindow(void *window); /* 0x0203a420 */
void PickRandomMessageFromBank29(); /* 0x0203a4c8 */
void PickRandomComicTitle(unsigned char *destination); /* 0x0203a648 */
void PickRandomMessageFromBank54(); /* 0x0203a708 */
void PickRandomMessageFromBank55(); /* 0x0203a7c8 */
void *DestructKeyboard(void *keyboard); /* 0x0203aa6c */
/* (keyboard, sprite, clear, pressed face, image, font, &text, queue): draws
 * the next character of `text` into the sprite's characters. */
void DrawKeyboardGlyph(void *keyboard, void *sprite, int clear, int pressed, void *image, void *font, void *text, int queue); /* 0x0203c3c8 */
void UpdateKeyboardOkButton(void *); /* 0x0203c970 */
u8 *GetKeyboardKeyString(void *); /* 0x0203cccc */
int DestructShelfMedia(void *item); /* 0x0203d6e4 */
void ClampInt_0203e654(s32 *value, s32 low, s32 high); /* 0x0203e654 */
void SaveShelf(void *); /* 0x020400f8 */
void LoadCasePalette(...); /* 0x02040c04 */
void DrawCaseCommonParts(void *box, void *header, int chart); /* 0x02040e78 */
void SetCaseKind(void *box, int kind); /* 0x020422a8 */
void SetCaseChartMark(void *box, void *mark); /* 0x02042c20 */ /* CreationCase.backSprite2AC */
unsigned MeasureMessageWidth(const char *text, int stopAtControl); /* 0x02042fa0 */
void DestructMessageWindow(void *); /* 0x0204364c */
void LoadMessageWindowThunk(void *); /* 0x02043688 */
u8 UpdateMessageWindow(void *window); /* 0x020437b0 */
void OpenMessageWindow(void *window, int delay); /* 0x02043aa0 */
void CloseMessageWindow(void *window, int delay); /* 0x02043ad0 */
void SetMessageWindowText(void *window, s32 text); /* 0x02043ae4 */
void ReleaseTutorialBalloon(...); /* 0x02044530 */
void **DestructMask(void *); /* 0x02045da8 */
void HideMask(void *a); /* 0x02045e50 */
u32 *DestructEventProc(void *); /* 0x02046c20 */
int ResumeTutorialScript(void *a); /* 0x02046d6c */
int IsAnimationFinished(u8 *motion); /* 0x02047940 */

#ifdef __cplusplus
}
#endif

#endif
