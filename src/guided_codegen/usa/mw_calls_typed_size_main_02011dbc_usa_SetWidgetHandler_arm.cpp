/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetWidgetHandler main_02011dbc_usa_SetWidgetHandler
/* NAMES END */
typedef unsigned char u8;
class Receiver;
typedef void (Receiver::*Callback)(void *);

extern "C" void SetWidgetHandler(u8 *self, Receiver *owner,
                                                   Callback handler) {
  *(Receiver **)(self + 0xdc) = owner;
  *(Callback *)(self + 0xe0) = handler;
}
