#include "wwdiy/widget.h"

/* Clears a message text: no source, no expanded copy, no arguments. */
void InitTextStringBuffer(MessageText *message)
{
  int i = 0;
  message->source = 0;
  message->text = 0;
  do {
    message->args[i] = 0;
    i++;
  } while (i < MESSAGE_ARGS);
}
