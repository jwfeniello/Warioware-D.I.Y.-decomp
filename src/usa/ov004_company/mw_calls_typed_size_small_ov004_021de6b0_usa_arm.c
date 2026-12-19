/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseCompanyLabels ov004_021de6b0_usa_call
#define ReadTechniqueStates ov004_021e37e4_usa_call
#define ReleaseImageBuffer target_01ff8364
#define gSaveManager target_021a2d24
#define FreeHeapLocked target_0200274c
#define GetTechniqueStatus target_0202a4fc
/* NAMES END */
#include "wwdiy/company.h"
#include "wwdiy/save.h"

extern SaveManager gSaveManager;
void ReleaseImageBuffer(CanvasSurface *image);
void FreeHeapLocked(void *block);
int GetTechniqueStatus(SaveManager *save, int kind, int technique);

/* Frees the label canvases and their font file. */
void ReleaseCompanyLabels(CompanyLabels *labels)
{
    int i, j, k;

    for (i = 0; i < COMPANY_PANELS; i++)
        ReleaseImageBuffer(&labels->panels[i]);
    for (j = 0; j < COMPANY_SPRITE_LABELS; j++)
        ReleaseImageBuffer(&labels->spriteLabels[j]);
    for (k = 0; k < COMPANY_ROW_LABELS; k++)
        ReleaseImageBuffer(&labels->rowLabels[k]);
    ReleaseImageBuffer(&labels->centered);
    if (labels->fontFile != 0) {
        FreeHeapLocked(labels->fontFile);
        labels->fontFile = 0;
    }
}

/* Reads the state of the dojo's 32 techniques from the save into
 * techniqueStates (0 locked, 1, 2, 3 complete). */
void ReadTechniqueStates(CompanyScene *scene)
{
    int i;

    for (i = 0; i < COMPANY_TECHNIQUES; i++) {
        /* A switch although the values are equal, as the matched code. */
        switch (GetTechniqueStatus(&gSaveManager, SAVE_KIND_GAME, i)) {
        case ENTRY_LOCKED:
            scene->techniqueStates[i] = 0;
            break;
        case ENTRY_UNLOCKED:
            scene->techniqueStates[i] = 1;
            break;
        case 2:
            scene->techniqueStates[i] = 2;
            break;
        case ENTRY_COMPLETE:
            scene->techniqueStates[i] = 3;
            break;
        }
    }
}
