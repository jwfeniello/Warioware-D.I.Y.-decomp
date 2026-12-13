/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsComicPanelDrawn main_02032224_usa_control_value
/* NAMES END */
typedef unsigned int u32;

/* Four 0xC00-byte pixel blocks follow the 0x100-byte creation header,
 * probably the four panels of a comic (SAVE_KIND_COMIC creations are
 * 0x3800 bytes). 0xC00 bytes are 96 x 64 4-bit pixels. */
#define PANEL_OFFSET 0x100
#define PANEL_SIZE 0xC00
#define PANEL_WORDS 0x300
#define PANELS 4

/* Returns 1 when panel `panel` (0-3) has a nonzero word, 0 when it is all
 * zero or `panel` is out of range. */
int IsComicPanelDrawn(unsigned char *creation, int panel) {
    u32 i;
    int word;
    int *words;

    if ((panel < 0) || (panel >= PANELS)) {
        return 0;
    }
    words = (int *)(creation + PANEL_OFFSET + (panel * PANEL_SIZE));
    i = 0;
    while (i < PANEL_WORDS) {
        word = *words;
        words++;
        if (word != 0) {
            return 1;
        }
        i += 1;
    }
    return 0;
}
