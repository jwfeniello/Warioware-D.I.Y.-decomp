/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawCaseCommonParts main_02040e78_usa_m2c_stackargs_sweep_sp2p4_frame_118_s
#define DrawCaseHeader target_0204128c
#define DrawAlignedSpriteLabel target_02041598
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define DrawCaseText target_020416b0
#define FormatCaseBrand target_02042e48
/* NAMES END */
#include "wwdiy/menu_ui.h"
#include "wwdiy/save.h"

void SetControlVisibility(MenuSprite *, int);
void SetEntryAnimation(MenuSprite *, int animation, int frame);
void DrawCaseHeader(CreationCase *, CreationHeader *);
void DrawAlignedSpriteLabel(CreationCase *, MenuSprite *, void *text, int, int, u8, u8, u8, u8, u8);
void DrawCaseText(CreationCase *, void *text, int);
void FormatCaseBrand(int *out, void *brand, int kind);

/* Draws what the packages of all kinds share: the title (caseTitle), the
 * brand with "Software", "Music" or "Publishing" (caseBrand; only for creations
 * made by the players), the label of kind and origin (caseOriginLabel), the
 * description, and the colours and shape (DrawCaseHeader). `chart` goes to
 * dateSource: where the back's date and figures come from.
 *
 * The label calls' arguments are kept in variables and the text buffer in
 * a padded struct: this gives the retail stack frame. */
void DrawCaseCommonParts(CreationCase *box, CreationHeader *header, int chart) {
    struct {
        int label;
        u8 rest[252];
    } frame;
    u8 argument9;
    u8 argument8;
    u8 argument7;
    u8 argument6;
    u8 argument5;
    int argument4;
    MenuSprite *brandSprite;
    int visible;
    MenuSprite *originSprite;

    if (header != 0) {
        if (box->caseTitle != 0) {
            header->title[SAVE_GAME_NAME_BYTES - 1] = 0;
            argument4 = 2;
            argument5 = 0xE;
            argument6 = 0;
            argument7 = 0;
            argument8 = 0;
            argument9 = 0;
            DrawAlignedSpriteLabel(box, box->caseTitle, header->title, 0xC, argument4, argument5, argument6, argument7, argument8, argument9);
        }
        brandSprite = box->caseBrand;
        if (brandSprite != 0) {
            if (header->origin == CREATION_OWN) {
                visible = 1;
            } else {
                visible = 0;
            }
            SetControlVisibility(brandSprite, visible);
            header->brand[SAVE_NAME_BYTES - 1] = 0;
            FormatCaseBrand(&frame.label, header->brand, box->kind);
            argument4 = 4;
            argument5 = 0xE;
            argument6 = 0;
            argument7 = 0;
            argument8 = 0;
            argument9 = 1;
            DrawAlignedSpriteLabel(box, box->caseBrand, &frame.label, 8, argument4, argument5, argument6, argument7, argument8, argument9);
        }
        originSprite = box->caseOriginLabel;
        if (originSprite != 0) {
            SetEntryAnimation(originSprite, 0, box->kind + (header->origin * 3));
        }
        header->description[sizeof(header->description) - 1] = 0;
        DrawCaseText(box, header->description, 1);
        box->dateSource = chart;
        DrawCaseHeader(box, header);
    }
}
