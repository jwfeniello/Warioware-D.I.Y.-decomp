/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructCompanyLabels ov004_021de4e0_usa_m2c_sweep_sp2p4_byte
#define LoadCompanyLabelFont ov004_021de674_usa_m2c_sweep_sp2p4_byte
#define ConstructImageBuffer target_01ff81c4
#define DestructImageBuffer target_01ff81fc
#define ConstructArrayElements target_020b5f70
#define SetRomDirectory target_0200136c
#define NNS_G2dFontInitAuto target_02089fc4
#define str_Common_ov004 target_021f0d98
#define str_PatternFont02_S_NFTR_ov004 target_021f0da0
#define LoadFile target_02001304
/* NAMES END */
#include "wwdiy/company.h"

/* Declared without parameters, as the matched code was built. */
void ConstructImageBuffer();
void DestructImageBuffer();
void SetRomDirectory();
void NNS_G2dFontInitAuto();
void ConstructArrayElements();
extern int str_Common_ov004;        /* "Common" */
extern int str_PatternFont02_S_NFTR_ov004;        /* "PatternFont02_S.NFTR" */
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
    SetRomDirectory(&str_Common_ov004);
    labels->fontFile = (void *)LoadFile(&str_PatternFont02_S_NFTR_ov004, 0);
    NNS_G2dFontInitAuto(labels->font, labels->fontFile);
}
