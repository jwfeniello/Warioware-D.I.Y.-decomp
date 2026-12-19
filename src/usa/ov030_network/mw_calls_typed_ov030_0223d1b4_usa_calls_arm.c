/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_SNDlEnd ov030_0223d1b4_usa_calls
#define gDwcUtilSound target_022557ac
#define DWCi_TSKlDelete target_02244c28
#define DWCi_HEAPlFree_ target_022438d8
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* Retail holds the address of gDwcUtilSound twice, so the second is a number. */
void DWCi_SNDlEnd(void)
{
    DWCi_TSKlDelete(TASKS_MAIN, gDwcUtilSound->task);
    DWCi_HEAPlFree_((void *)0x022557AC);
}
