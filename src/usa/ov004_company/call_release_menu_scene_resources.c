#include "wwdiy/company.h"

void ReleaseCompanySceneResources(CompanyScene *scene);

/* Releases the scene's resources (ReleaseCompanySceneResources); probably a
 * virtual method of the scene (its vtable entries are not mapped yet). */
void CallReleaseMenuSceneResources(CompanyScene *scene) {
    ReleaseCompanySceneResources(scene);
}
