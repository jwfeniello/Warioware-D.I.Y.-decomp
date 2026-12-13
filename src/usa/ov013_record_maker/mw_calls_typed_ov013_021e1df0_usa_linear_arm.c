/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawRecordTitle ov013_021e1df0_usa_linear
#define DrawSpriteText_0203753c target_0203753c
#define DrawSpriteText_0203779c target_0203779c
#define gFont target_021a0a38
/* NAMES END */
#include "wwdiy/record_home.h"

/* The title's last byte: the title is at most 24 bytes. */
#define TITLE_END 24

/* Read through its address as an integer, as the matched source did: the
 * address is then loaded once and kept; read as a plain pointer variable
 * it is loaded twice. */
extern RecordFile *gSaveWriteRecord[];
extern void DrawSpriteText_0203753c(void *, void *);
extern void DrawSpriteText_0203779c(void *, void *, void *, int, int, int);

/* Draws the record's title (cut to 24 bytes) on the title page
 * (titleSprites[0], with gFont) and on topSprites[HOME_TOP_TITLE]. */
void DrawRecordTitle(RecordHome *home) {
    RecordFile *record = *(RecordFile **)((unsigned int)gSaveWriteRecord);
    record->title[TITLE_END] = 0;
    DrawSpriteText_0203779c(&home->titleSprites[0], record->title, gFont, 0x12, 2, 3);
    record = *(RecordFile **)((unsigned int)gSaveWriteRecord);
    record->title[TITLE_END] = 0;
    DrawSpriteText_0203753c(&home->topSprites[HOME_TOP_TITLE], record->title);
}
