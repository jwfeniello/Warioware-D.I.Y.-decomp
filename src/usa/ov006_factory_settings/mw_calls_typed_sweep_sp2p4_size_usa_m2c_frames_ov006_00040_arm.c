/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawBrandLabels ov006_021e1110_usa_m2c_sweep_sp2p4_frame_100_s
#define FormatRecordLabelText target_02042e48
#define DrawSpriteLabel_021e116c target_021e116c
/* NAMES END */
#include "wwdiy/factory_settings.h"

int FormatRecordLabelText();
void DrawSpriteLabel_021e116c();

/* The brand labels: brandSprites[3 + kind] for the three kinds of
 * creation (games, records, comics). */
#define BRAND_LABEL_FIRST 3
#define BRAND_LABELS 3

/* Draws `brand` on the three brand labels: FormatRecordLabelText joins it
 * with the name of each kind of creation (bank 0 messages 0x11-0x13). */
void DrawBrandLabels(FactoryScene *scene, const char *brand) {
    struct {
        char text[256];
    } frame;

    int kind;

    kind = 0;
    do {
        FormatRecordLabelText(frame.text, brand, kind);
        DrawSpriteLabel_021e116c(scene, &scene->brandSprites[kind + BRAND_LABEL_FIRST], frame.text);
        kind += 1;
    } while (kind < BRAND_LABELS);
}
