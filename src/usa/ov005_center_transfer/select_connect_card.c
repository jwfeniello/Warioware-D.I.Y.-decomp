#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern SceneCallback gCenterStepResetConnectCards;
#define kResetConnectCards gCenterStepResetConnectCards  /* 021e4b0c */

/* Chooses a card of the first menu: red frame, and the worker says what it
 * is for. */
void SelectConnectCard(CenterScene *scene, MenuSprite *card, int connection, int message)
{
  const char *text;
  if (scene->connection == connection) {
    return;
  }
  scene->connection = connection;
  SelectControl(scene, card, kResetConnectCards);
  text = GetMessageString((void *)((unsigned int)gMessageBank), message);
  ShowHint(scene, text, 0);
  return;
}
