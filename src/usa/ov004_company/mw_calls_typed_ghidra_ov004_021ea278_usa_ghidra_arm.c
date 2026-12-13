/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PreviousExplanationPage ov004_021ea278_usa_ghidra
/* NAMES END */
#include "wwdiy/company.h"

/* Moves to the previous explanation page unless on the first. */
void PreviousExplanationPage(CompanyScene *scene)
{
  if (scene->hintPage != 0)
    scene->hintPage--;
}
