/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NextExplanationPage ov004_021ea244_usa_ghidra
#define gTechniquePageCounts target_021ea6dc
/* NAMES END */
#include "wwdiy/company.h"
typedef unsigned char u8;

extern short gCompanyEntry;
/* data_ov004_021ea6dc: the number of explanation pages per technique. */
extern u8 gTechniquePageCounts[];

/* Moves to the next explanation page unless on the last page of the
 * technique gCompanyEntry. */
void NextExplanationPage(CompanyScene *scene)
{
  if (scene->hintPage < gTechniquePageCounts[gCompanyEntry] - 1)
    scene->hintPage++;
}
