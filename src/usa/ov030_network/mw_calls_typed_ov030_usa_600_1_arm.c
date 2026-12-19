/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_FNTlRenewBg ov030_02243454_usa_typed
#define DWCi_LSTlForm ov030_022441c0_usa_typed
#define DWCi_OBJlFormGx ov030_022443a0_usa_typed
#define gDwcUtilText target_022557e4
#define DWCi_HEAPlAllocEx target_022438b4
#define DWCi_QUElPopBack target_02242908
#define gDwcUtilOam target_0225580c
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* Marks a BG text as changed: the V-blank task uploads it. */
void DWCi_FNTlRenewBg(UtilText *text)
{
    if (text == &gDwcUtilText->bgTexts[0])
        gDwcUtilText->dirty[0] = 1;
    else
        gDwcUtilText->dirty[1] = 1;
}

/* An empty list: its head and its tail. */
UtilList *DWCi_LSTlForm(void)
{
    UtilList *list;

    list = DWCi_HEAPlAllocEx(sizeof(UtilList), 4);
    list->head.prev = 0;
    list->head.next = &list->tail;
    list->tail.prev = &list->head;
    list->tail.next = 0;
    return list;
}

/* Takes one of a screen's sprites. */
OamAttr *DWCi_OBJlFormGx(int screen)
{
    return DWCi_QUElPopBack(gDwcUtilOam->freeOam[screen]);
}
