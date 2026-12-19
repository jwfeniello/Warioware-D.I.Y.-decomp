/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CenterSingleBalloonLine main_02045c94_usa_m2c_consensus_abi_sweep_sp2p4_byte
#define CountMessageLines target_020430ec
/* NAMES END */
#include "wwdiy/menu_ui.h"

int CountMessageLines(unsigned char *text);

/* The text box starts again at its first line: pen y 0, or 5 when the text
 * from here to the next clear is a single line, which is then centred. The
 * return value is left over from the code and not used. */
void *CenterSingleBalloonLine(TutorialBalloon *balloon) {
    int lines;
    unsigned char *text;

    balloon->penY = 0;
    text = (unsigned char *)((int)balloon->text.text + balloon->position);
    if (text == 0) {
        return text;
    }
    lines = CountMessageLines(text);
    if (lines == 1) {
        lines = (int)((unsigned char *)balloon + 0x1300);
        *(short *)((unsigned char *)lines + 0xFE) = 5; /* penY; through `lines` as in the retail code */
    }
    return (void *)lines;
}
