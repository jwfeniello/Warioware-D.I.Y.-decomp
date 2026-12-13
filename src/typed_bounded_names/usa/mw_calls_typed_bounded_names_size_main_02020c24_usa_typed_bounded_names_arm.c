/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTransferConfigName main_02020c24_usa_typed_bounded_names
/* NAMES END */
typedef unsigned int u32;
typedef unsigned short u16;
#include "wwdiy/transfer_worker.h"

/* Copies a UTF-16 name of up to 25 characters into the worker settings'
 * name and fills the rest of its 26 halfwords with zeros. A null name
 * leaves it unchanged. */
void SetTransferConfigName(TransferConfig *config, const u16 *name)
{
  int i;

  if ( name != 0 )
  {
    for ( i = 0; i < TRANSFER_NAME_CHARS - 1 && name[i] != 0; ++i )
      config->name.chars[i] = name[i];
    while ( i < TRANSFER_NAME_CHARS )
      config->name.chars[i++] = 0;
  }
}
