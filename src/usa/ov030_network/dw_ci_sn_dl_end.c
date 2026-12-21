#include "wwdiy/dwc_move.h"

/* Retail holds the address of gDwcUtilSound twice, so the second is a number. */
void DWCi_SNDlEnd(void)
{
    DWCi_TSKlDelete(TASKS_MAIN, gDwcUtilSound->task);
    DWCi_HEAPlFree_((void *)0x022557AC);
}
