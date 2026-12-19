#include "wwdiy/center_exchange.h"
extern unsigned char target_022084dc[];      /* " ", shown for no text */
extern void target_02043ae4();               /* OpenMessageWindow */

/* ShowHint: types `text` in the message window on the top screen. The text
 * shown already is not typed again unless `again` is set. */
void ov005_021fc71c_usa_ast(CenterScene *scene, char *text, int again)
{
  CenterScene *unused;
  unused = scene;
  if (text != ((char *) 0x0))
  {
    ;
  }
  if ((text == ((char *) 0x0)) || (((char *) ((int) ((char) (*text)))) == ((char *) 0x0)))
  {
    text = (char *) ((unsigned int) target_022084dc);
  }
  if (((int) text == scene->hint) && (again == 0))
  {
    return;
  }
  target_02043ae4(scene->base.messageWindow, (int) text);
  scene->hint = (int) text;
  return;
}
