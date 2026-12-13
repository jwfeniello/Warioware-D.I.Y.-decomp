/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructMpScanBuffers main_0201d690_usa_buffer_layout
/* NAMES END */
#include "wwdiy/multiplayer.h"
typedef unsigned int u32;
typedef unsigned char u8;

/* The scan buffers of the session, MpMgr + 0x1B50 (MpMgr.scanBufferSpace
 * to MpMgr.scanParam). */
typedef struct MpScanBuffers {
  u8 scanBufferSpace[0xE0];
  void *scanBuffer;             /* 0xE0 */
  u8 scanParamSpace[0x40];
  MpScanParam *scanParam;       /* 0x124 */
} MpScanBuffers;

/* Constructor of the scan buffers: points scanBuffer and scanParam at the
 * first 32-byte aligned address of their space (WM needs the alignment).
 * The second address is computed through a local pointer, as matched. */
void ConstructMpScanBuffers(MpScanBuffers *buffers)

{
  buffers->scanBuffer = (void *)((u32)((u8 *)buffers + 0x1f) & 0xffffffe0);
  u8 *p = buffers->scanParamSpace;
  buffers->scanParam = (MpScanParam *)((u32)(p + 31) & 0xffffffe0);
  return;
}
