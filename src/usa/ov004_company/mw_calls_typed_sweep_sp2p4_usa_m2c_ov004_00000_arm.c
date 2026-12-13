/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructCompanyLabels ov004_021de4e0_usa_m2c_sweep_sp2p4_byte
#define LoadCompanyLabelFont ov004_021de674_usa_m2c_sweep_sp2p4_byte
#define ConstructImageBuffer target_01ff81c4
#define DestructImageBuffer target_01ff81fc
#define ConstructArrayElements target_020b5f70
#define LoadTwoResources target_0200136c
#define NNS_G2dFontInitAuto target_02089fc4
#define LoadFile target_02001304
/* NAMES END */
#include "wwdiy/company.h"

/* Declared without parameters, as the matched code was built. */
void ConstructImageBuffer();
void DestructImageBuffer();
void LoadTwoResources();
void NNS_G2dFontInitAuto();
void ConstructArrayElements();
extern int target_021f0d98;        /* "Common" */
extern int target_021f0da0;        /* "PatternFont02_S.NFTR" */
int LoadFile();

/* Constructs the label canvases (CompanyLabels): every surface, and no
 * font file yet. */
void *ConstructCompanyLabels(CompanyLabels *labels) {
    ConstructArrayElements(labels->panels, COMPANY_PANELS, sizeof(CanvasSurface), ConstructImageBuffer, DestructImageBuffer);
    ConstructArrayElements(labels->spriteLabels, COMPANY_SPRITE_LABELS, sizeof(CanvasSurface), ConstructImageBuffer, DestructImageBuffer);
    ConstructArrayElements(labels->rowLabels, COMPANY_ROW_LABELS, sizeof(CanvasSurface), ConstructImageBuffer, DestructImageBuffer);
    ConstructImageBuffer(&labels->centered);
    labels->fontFile = 0;
    return labels;
}

/* Loads Common/PatternFont02_S.NFTR and sets up the labels' font from it. */
void LoadCompanyLabelFont(CompanyLabels *labels) {
    LoadTwoResources(&target_021f0d98);
    labels->fontFile = (void *)LoadFile(&target_021f0da0, 0);
    NNS_G2dFontInitAuto(labels->font, labels->fontFile);
}
