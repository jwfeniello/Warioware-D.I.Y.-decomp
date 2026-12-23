typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
#include "wwdiy/save_access.h"

extern "C" {
int CountActiveMicrogameObjects(u8 *game);
short GetDisplayObjectY(EditorControl *);
void SetControlVisibility(EditorControl *, int visible), SetSpriteAnimationIndex(u8 *image, short),
    DrawObjectLabelText(MicrogameEditor *, int object, EditorControl *label, void *text, int color);
void *GetObjectName(u8 *game, int object);
}

/* The game being edited. */
#define EDITED_GAME ((u8 *)gSaveManager.writeRecord)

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
    int count = CountActiveMicrogameObjects(EDITED_GAME);
    int selected;
    for (selected = 0; selected < count; selected++) {
        if (editor->object == editor->objectOrder[selected])
            break;
    }
    unsigned redrawn = (*(unsigned *)&editor->control.time >> 12) % count;
    int i = 0;
    if (count > 0)
      for (; i < count; ++i) {
        int object = editor->objectOrder[i];
        EditorControl *card;
        if (i == selected) {
            card = CARD(editor, object);
            SPRITE_PALETTE(card) = PALETTE_SELECTED;
        } else if (CARD_PICTURE_Y(editor, object) + CARD_PICTURE(editor, object)->originY > NAME_COLOR_SPLIT_Y) {
            card = CARD(editor, object);
            SPRITE_PALETTE(card) = PALETTE_OTHER;
            SetSpriteAnimationIndex(CARD_PICTURE(editor, object)->image, ANIMATION_NOT_SELECTED);
            if (redrawn == i)
                DrawObjectLabelText(editor, object, CARD_NAME(editor, object),
                                    GetObjectName(EDITED_GAME, object), NAME_COLOR_BELOW);
        } else {
            card = CARD(editor, object);
            SPRITE_PALETTE(card) = PALETTE_OTHER;
            SetSpriteAnimationIndex(CARD_PICTURE(editor, object)->image, ANIMATION_NOT_SELECTED);
            if (redrawn == i)
                DrawObjectLabelText(editor, object, CARD_NAME(editor, object),
                                    GetObjectName(EDITED_GAME, object), NAME_COLOR_ABOVE);
        }
        if (GetDisplayObjectY(card) < CARDS_TOP || GetDisplayObjectY(card) > CARDS_BOTTOM) {
            SetControlVisibility(CARD_PICTURE(editor, object), 0);
            SetControlVisibility(card, 0);
            SetControlVisibility(CARD_NAME(editor, object), 0);
        } else {
            SetControlVisibility(CARD_PICTURE(editor, object), 1);
            SetControlVisibility(card, 1);
            SetControlVisibility(CARD_NAME(editor, object), 1);
        }
    }
}
