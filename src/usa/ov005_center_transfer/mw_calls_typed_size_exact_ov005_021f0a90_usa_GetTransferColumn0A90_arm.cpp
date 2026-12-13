/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetTransferColumn0A90 ov005_021f0a90_usa_GetTransferColumn0A90
/* NAMES END */
typedef unsigned char u8;
struct Layout {
  u8 pad[256];
  u8 bytes[8];
};
struct Transfer {
  u8 pad[0x1680];
  int count;
  u8 pad2[0x8c80 - 0x1684];
  u8 cols[16][640];
};
extern "C" Transfer *target_021a2b90;

extern "C" u8 *GetTransferColumn0A90(void *, int i) {
  Transfer *s = target_021a2b90;
  Layout *z = 0;
  int col = i * 640;
  unsigned t = (unsigned)z->bytes;
  t *= s->count;
  t += col;
  return s->cols[0] + t;
}
