#include "wwdiy/company.h"

/* Declared without parameters, as the matched code was built. */
void ConstructImageBuffer();
void DestructImageBuffer();
void SetRomDirectory();
void NNS_G2dFontInitAuto();
void __cxa_vec_ctor();
extern int str_Common_ov004;        /* "Common" */
extern int str_PatternFont02_S_NFTR_ov004;        /* "PatternFont02_S.NFTR" */
int LoadFile();

/* Constructs the label canvases (CompanyLabels): every surface, and no
 * font file yet. */
void *ConstructCompanyLabels(CompanyLabels *labels) {
    __cxa_vec_ctor(labels->panels, COMPANY_PANELS, sizeof(CanvasSurface), ConstructImageBuffer, DestructImageBuffer);
    __cxa_vec_ctor(labels->spriteLabels, COMPANY_SPRITE_LABELS, sizeof(CanvasSurface), ConstructImageBuffer, DestructImageBuffer);
    __cxa_vec_ctor(labels->rowLabels, COMPANY_ROW_LABELS, sizeof(CanvasSurface), ConstructImageBuffer, DestructImageBuffer);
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
