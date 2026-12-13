/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitCompanyLabels ov004_021de5bc_usa_m2c_stackargs_sweep_sp2p4_natural_o2p
#define InitCanvasSurface target_01ff82f0
#define LoadCompanyLabelFont target_021de674
/* NAMES END */
#include "wwdiy/company.h"

void InitCanvasSurface(CanvasSurface *surface, int widthTiles, unsigned int heightTiles);
void LoadCompanyLabelFont(CompanyLabels *labels);

/* Prepares the label canvases: empties both text caches, loads the font,
 * and sizes the surfaces (panels 28 x 16 tiles, sprite labels 10 x 2, row
 * labels 22 x 2, the centred label 20 x 2). */
void InitCompanyLabels(CompanyLabels *labels) {
    /* One counter per loop; a single shared counter compiles to different
     * register use. */
    int panel;
    int label;
    int row;

    labels->spriteLabelCount = 0;
    labels->rowLabelCount = 0;
    LoadCompanyLabelFont(labels);
    panel = 0;
    do {
        InitCanvasSurface(&labels->panels[panel], 28, 16U);
        panel += 1;
    } while (panel < COMPANY_PANELS);
    label = 0;
    do {
        InitCanvasSurface(&labels->spriteLabels[label], 10, 2U);
        label += 1;
    } while (label < COMPANY_SPRITE_LABELS);
    row = 0;
    do {
        InitCanvasSurface(&labels->rowLabels[row], 22, 2U);
        row += 1;
    } while (row < COMPANY_ROW_LABELS);
    InitCanvasSurface(&labels->centered, 20, 2U);
}
