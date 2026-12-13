/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructCompanyLabels ov004_021de560_usa_typed
#define DestroyArray target_020b6020
#define DestructImageBuffer target_01ff81fc
#define ReleaseCompanyLabels target_021de6b0
/* NAMES END */
#include "wwdiy/company.h"
typedef unsigned int u32;

extern void * DestructImageBuffer();
/* The C++ runtime's array destructor: (array, count, element size,
 * destructor). */
extern void DestroyArray();
extern void ReleaseCompanyLabels();

/* DestructImageBuffer's address (0x01FF81FC, ITCM), the destructor of a
 * CanvasSurface. The retail code passes it as a constant; a function
 * pointer would add a relocation. */
#define CANVAS_SURFACE_DESTRUCTOR 0x01ff81fcu

/* The destructor of the label canvases (CompanyLabels; the scene's
 * destructor calls it on CompanyScene.labels): releases them
 * (ReleaseCompanyLabels), then destroys the surfaces in reverse order. */
void * DestructCompanyLabels(CompanyLabels *labels)
{
  ReleaseCompanyLabels((int)labels);
  DestructImageBuffer(&labels->centered);
  DestroyArray((int)labels->rowLabels, COMPANY_ROW_LABELS, sizeof(CanvasSurface), CANVAS_SURFACE_DESTRUCTOR);
  DestroyArray((int)labels->spriteLabels, COMPANY_SPRITE_LABELS, sizeof(CanvasSurface), CANVAS_SURFACE_DESTRUCTOR);
  DestroyArray((int)labels->panels, COMPANY_PANELS, sizeof(CanvasSurface), CANVAS_SURFACE_DESTRUCTOR);
  return labels;
}
