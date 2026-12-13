/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WaitCardReady main_02003274_usa_variable_lifetimes
#define CardReadStatusByte target_02003068
/* NAMES END */
#include "wwdiy/system.h"
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

#define REG_VCOUNT (*(volatile u16 *)0x4000006u)
extern unsigned char CardReadStatusByte();

/* Polls the save chip's status until it reports ready, giving up after
 * `limit` changes of the scanline counter (no limit when negative).
 * Stores each status in gCardNand.status and, once ready, its bits 2-3 in
 * statusBits. Returns 0 on CARD_STATUS_ERROR or a timeout, 1 when ready. */
int WaitCardReady(int limit)
{
  int line;
  unsigned int status;
  int waited;

  waited = 1;
  status = CardReadStatusByte(gCardNand.commandFlags);
  gCardNand.status = status;
  if ( (status & CARD_STATUS_ERROR) != 0 )
    return 0;
  line = REG_VCOUNT;
  while ( (status & CARD_STATUS_READY) == 0 )
  {
    if ( limit >= 0 && line != REG_VCOUNT )
    {
      if ( ++waited > limit )
        return 0;
      line = REG_VCOUNT;
    }
    status = CardReadStatusByte(gCardNand.commandFlags);
    gCardNand.status = status;
    if ( (status & CARD_STATUS_ERROR) != 0 )
      return 0;
  }
  gCardNand.statusBits = (status >> 2) & 3;
  return 1;
}
