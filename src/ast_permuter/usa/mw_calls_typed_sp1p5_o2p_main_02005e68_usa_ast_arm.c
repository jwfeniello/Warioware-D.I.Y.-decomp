/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FreeSoundDataBuffers main_02005e68_usa_ast
#define ReleaseHandle_0208dba4 target_0208dba4
#define FreeHeapLocked target_0200274c
/* NAMES END */
#include "wwdiy/system.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

/* Declared without its argument: the block's address is already in r0
 * from the test before the call, as in the retail code. */
void FreeHeapLocked(void);
void ReleaseHandle_0208dba4(s32 *);

/* Destroys the two extra sound heaps (ReleaseHandle_0208dba4, probably
 * NNS_FndDestroyExpHeap) and frees their blocks. The fields are addressed
 * by byte offsets as in the matched source; sound->heaps[i] and
 * sound->blocks[i] compile with other registers. */
void FreeSoundDataBuffers(SoundSystem *sound)
{
  s32 *heap;
  s32 i;
  void *base;
  void *slot;
  i = 0;
  do
  {
    slot = ((void *) sound + (i * 4)) + 0xD5030;             /* heaps[i] - 4 */
    heap = *((s32 **) (((u8 *) slot) + 4));
    if (heap != 0)
    {
      ReleaseHandle_0208dba4(heap);
    }
    base = sound;
    base = base + (i * 4);
    *((s32 **) (((u8 *) slot) + 4)) = 0;
    if ((*((s32 *) (((u8 *) base) + 0xD4000))) != 0)          /* blocks[i] */
    {
      FreeHeapLocked();
      *((s32 *) (((u8 *) base) + 0xD4000)) = 0;
    }
    i += 1;
  }
  while (i < 2);
}
