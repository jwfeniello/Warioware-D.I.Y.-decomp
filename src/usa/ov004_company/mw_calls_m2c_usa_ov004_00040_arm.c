/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallReleaseMenuSceneResources ov004_021e4190_usa_m2c
#define ReleaseCompanySceneResources target_021e3f28
/* NAMES END */
#include "wwdiy/company.h"

void ReleaseCompanySceneResources(CompanyScene *scene);

/* Releases the scene's resources (ReleaseCompanySceneResources); probably a
 * virtual method of the scene (its vtable entries are not mapped yet). */
void CallReleaseMenuSceneResources(CompanyScene *scene) {
    ReleaseCompanySceneResources(scene);
}
