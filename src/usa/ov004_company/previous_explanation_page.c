#include "wwdiy/company.h"

/* Moves to the previous explanation page unless on the first. */
void PreviousExplanationPage(CompanyScene *scene)
{
  if (scene->hintPage != 0)
    scene->hintPage--;
}
