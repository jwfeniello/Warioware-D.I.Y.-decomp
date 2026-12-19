/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateEditorObjectCards ov019_021ebe20_usa_UpdateEditorObjectListEntries
#define SetControlVisibility target_0200ea20
#define gSaveWriteRecord target_021cb850
#define GetDisplayObjectY target_0200eeec
#define SetSpriteAnimationIndex target_0200aa2c
#define DrawObjectLabelText target_021f17e0
#define GetObjectName target_02030f94
#define CountActiveMicrogameObjects target_020313b4
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

extern "C" {
extern u8 *gSaveWriteRecord; /* the game being edited */
int CountActiveMicrogameObjects(u8 *game);
short GetDisplayObjectY(EditorControl *);
void SetControlVisibility(EditorControl *, int visible), SetSpriteAnimationIndex(u8 *image, short),
    DrawObjectLabelText(MicrogameEditor *, int object, EditorControl *label, void *text, int color);
void *GetObjectName(u8 *game, int object);
}

/* The sprite attributes of a control (attr164). */
struct SpriteAttributes {
    unsigned short rest : 12, palette : 4;
};
#define SPRITE_PALETTE(control) (((SpriteAttributes *)&(control)->attr164)->palette)
#define PALETTE_SELECTED 0
#define PALETTE_OTHER 2

/* An array of controls by its offset; indexing the members compiles
 * differently. */
#define CONTROLS_AT(editor, offset) ((EditorControl *)((u8 *)(editor) + (offset)))
MICROGAME_EDITOR_FIELD(MicrogameEditor, controls232E0, 0x232E0);
MICROGAME_EDITOR_FIELD(MicrogameEditor, controls24870, 0x24870);
MICROGAME_EDITOR_FIELD(MicrogameEditor, controls25E00, 0x25E00);

/* The three controls of an object's card in the list: the card, a second
 * sprite on it (probably the object's picture frame) and the object's name. */
#define CARD(editor, object) (&CONTROLS_AT(editor, 0x232E0)[object])
#define CARD_PICTURE(editor, object) (&CONTROLS_AT(editor, 0x24870)[object])
/* CARD_PICTURE(editor, object)->y, added up in the retail code's order. */
#define CARD_PICTURE_Y(editor, object)                                                             \
    (*(short *)((u8 *)(editor) + (object) * (int)sizeof(EditorControl) + 0x24870 + 0x16))
#define CARD_NAME(editor, object) (&CONTROLS_AT(editor, 0x25E00)[object])
#define ANIMATION_NOT_SELECTED 218
/* The name's colour is 14 when the picture is below this y, else 12. */
#define NAME_COLOR_SPLIT_Y 60
#define NAME_COLOR_ABOVE 12
#define NAME_COLOR_BELOW 14
/* Cards are shown between these screen rows. */
#define CARDS_TOP 20
#define CARDS_BOTTOM 100

/* Updates the cards of the objects with AI, in the layer order
 * (objectOrder): the selected object's card gets palette 0, the others
 * palette 2. Of the others' names one is drawn anew per tick, in turn
 * (probably because drawing is slow), in a colour that depends on the
 * place. Cards scrolled out of the list's area are hidden. */
extern "C" void UpdateEditorObjectCards(MicrogameEditor *editor) {
    int count = CountActiveMicrogameObjects(gSaveWriteRecord), selected;
    {
        selected = 0;
        for (;;) {
            if (!(selected < count))
                break;
            if (editor->object == editor->objectOrder[selected])
                break;
            ++selected;
        }
    }
    unsigned redrawn = (*(unsigned *)&editor->control.time >> 12) % count;
    if (count > 0)
        for (int i = 0; i < count; ++i) {
            signed char object = editor->objectOrder[i];
            EditorControl *name = CARD_NAME(editor, object);
            EditorControl *picture = CARD_PICTURE(editor, object);
            if (i == selected)
                SPRITE_PALETTE(CARD(editor, object)) = PALETTE_SELECTED;
            else if (CARD_PICTURE_Y(editor, object) + picture->originY > NAME_COLOR_SPLIT_Y) {
                SPRITE_PALETTE(CARD(editor, object)) = PALETTE_OTHER;
                SetSpriteAnimationIndex(picture->image, ANIMATION_NOT_SELECTED);
                if (redrawn == i)
                    DrawObjectLabelText(editor, object, name,
                                        GetObjectName(gSaveWriteRecord, object), NAME_COLOR_BELOW);
            } else {
                SPRITE_PALETTE(CARD(editor, object)) = PALETTE_OTHER;
                SetSpriteAnimationIndex(picture->image, ANIMATION_NOT_SELECTED);
                if (redrawn == i)
                    DrawObjectLabelText(editor, object, name,
                                        GetObjectName(gSaveWriteRecord, object), NAME_COLOR_ABOVE);
            }
            if (GetDisplayObjectY(CARD(editor, object)) < CARDS_TOP ||
                GetDisplayObjectY(CARD(editor, object)) > CARDS_BOTTOM) {
                SetControlVisibility(picture, 0);
                SetControlVisibility(CARD(editor, object), 0);
                SetControlVisibility(name, 0);
            } else {
                SetControlVisibility(picture, 1);
                SetControlVisibility(CARD(editor, object), 1);
                SetControlVisibility(name, 1);
            }
        }
}
