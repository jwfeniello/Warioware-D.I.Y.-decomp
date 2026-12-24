#include "wwdiy/menu_ui.h"
#include "wwdiy/decls/itcm.h"
#include "wwdiy/decls/main_menu_ui.h"
#include "wwdiy/decls/main_system.h"
typedef unsigned char u8;

struct Receiver {};
typedef void (Receiver::*Callback)(void *);

/* NNSG2dFont: the font data and the function that takes the next character. */
struct Font {
    void *data;
    unsigned short (*nextCharacter)(u8 **text);
};

extern "C" {
extern u8 gFont[];
extern const SceneCallback gKeyboardHandlers[]; /* by enum KeyboardHandler */
void DrawKeyboardKey(Keyboard *, int key, int pressed);
void ClearMotion(void *);
void PushShownMotionKeyframe(void *, int, int, int, int, int);
void PushMotionKeyframe(void *, int, int, int, int, int, int);
int IsDakutenCharacter(void *, u8 *);
int IsHandakutenCharacter(void *, u8 *);
int IsBlankChar(void *, u8 *);
int ConvertMessageCharacter_0203cb10(void *, u8 *); /* adds a dakuten */
int ConvertMessageCharacter_0203cba8(void *, u8 *); /* adds a handakuten */
int IsEmptyKeyboardCell(void *, const u8 *);
int GetUtf8SequenceLength(u8 *);
void MoveKeyboardCursor(void *, int);
}

#define KEYBOARD_SOUND_KEY 19

/* The press handler of a character key: shows the key pressed for 8 frames
 * and puts its character into the text. A dakuten or handakuten key changes
 * the last character typed instead, if that can take the mark. Empty cells
 * before the cursor become spaces, the cell is drawn, the cursor moves on
 * (except at the last cell), then onChange, the OK button and the key sound. */
extern "C" void PressKeyboardKey(Keyboard *keyboard, MenuSprite *key) {
    DrawKeyboardKey(keyboard, key->id, 1);
    ClearMotion(key->motion);
    PushShownMotionKeyframe(key->motion, 0, -1, 0, 0, 0);
    PushMotionKeyframe(key->motion, 8, -1, 0, 0, 0, 9);
    key->callbackA4 = gKeyboardHandlers[KEYBOARD_HANDLER_KEY_RELEASE];

    /* the page's string holds one character per key */
    u8 *text = GetKeyboardKeyString(keyboard);
    Font *font = (Font *)gFont;
    for (int i = 0; i < key->id; i++) {
        font->nextCharacter(&text);
        while (*text == '\r' || *text == '\n')
            text++;
    }

    int cell = keyboard->cursorIndex;
    int moves = 1; /* whether the cursor goes on to the next cell */
    if (IsDakutenCharacter(keyboard, text)) {
        if (IsBlankChar(keyboard, keyboard->text[cell])) {
            if (cell >= 1)
                cell--;
        }
        if (!ConvertMessageCharacter_0203cb10(keyboard, keyboard->text[cell]))
            moves = 0;
        else if (keyboard->cursorIndex != cell)
            moves = 0;
    } else if (IsHandakutenCharacter(keyboard, text)) {
        if (IsBlankChar(keyboard, keyboard->text[cell])) {
            if (cell >= 1)
                cell--;
        }
        if (!ConvertMessageCharacter_0203cba8(keyboard, keyboard->text[cell]))
            moves = 0;
        else if (keyboard->cursorIndex != cell)
            moves = 0;
    } else {
        for (int i = 0; i < KEYBOARD_CELL_BYTES; i++)
            keyboard->text[cell][i] = 0;
        for (int i = 0; i < GetUtf8SequenceLength(text); i++)
            keyboard->text[cell][i] = text[i];
    }
    for (int i = 0; i < cell; i++) {
        if (IsEmptyKeyboardCell(keyboard, keyboard->text[i])) {
            keyboard->text[i][0] = ' ';
            keyboard->text[i][1] = 0;
            keyboard->text[i][2] = 0;
        }
    }

    CanvasSurface *image = &keyboard->cellImages[cell];
    InitCanvasSurface(image, 2, 2);
    text = keyboard->text[cell];
    DrawKeyboardGlyph(keyboard, &keyboard->cells[cell], 1, 0, image, font, &text, 1);

    if (moves) {
        if (keyboard->cursorIndex < keyboard->length - 1) {
            keyboard->cursorIndex++;
            MoveKeyboardCursor(keyboard, 0);
        }
    }
    Receiver *receiver = (Receiver *)keyboard->list.receiver;
    if (receiver != 0 && *(Callback *)&keyboard->onChange != 0)
        (receiver->*(*(Callback *)&keyboard->onChange))(keyboard);
    UpdateKeyboardOkButton(keyboard);
    PlaySoundEffect(keyboard->sound, KEYBOARD_SOUND_KEY);
}
