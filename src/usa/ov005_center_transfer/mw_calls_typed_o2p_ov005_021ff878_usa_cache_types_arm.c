/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ExchangeNames ov005_021ff878_usa_cache_types
#define SendToPartner target_021ff5e0
#define ReceiveFromPartner target_021ff694
/* NAMES END */
#include "wwdiy/center_exchange.h"
/* gSaveManager.record.playerName */
#define gPlayerName target_021a2d5f
extern unsigned char gPlayerName[];
extern unsigned char gCenterSteps[];
extern void SendToPartner();
extern void ReceiveFromPartner();

/* Sends the player's name to the partner and waits for the partner's. Its
 * terminator is copied from a zero byte of the callback table. */
void ExchangeNames(CenterScene *scene)
{
  unsigned int i;
  int name;

  name = (int)scene->ownName;
  i = 0;
  do {
    *(unsigned char *)(name + i) = *(unsigned char *)(i + ((unsigned int)gPlayerName));
    i = i + 1;
  } while (i < SAVE_NAME_BYTES);
  *(unsigned char *)((int)scene->ownName + SAVE_NAME_BYTES - 1) = (*(unsigned char *)(gCenterSteps+0x2));
  SendToPartner(scene,CENTER_PORT_DATA,(unsigned char *)scene->ownName,CENTER_NAME_BYTES);
  ReceiveFromPartner(scene,CENTER_PORT_DATA,(int)scene->partnerName,CENTER_NAME_BYTES);
  return;
}
