#include "wwdiy/company.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/ov004_company.h"
typedef unsigned char u8;


/* Moves to the next explanation page unless on the last page of the
 * technique gCompanyEntry. */
void NextExplanationPage(CompanyScene *scene)
{
  if (scene->hintPage < gTechniquePageCounts[gCompanyEntry] - 1)
    scene->hintPage++;
}
