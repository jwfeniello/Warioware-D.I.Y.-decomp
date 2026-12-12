/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectChannelTransferSize main_0201d820_usa_SelectChannelTransferSize
#define GetChannelBuffer target_0201eb90
#define GetReceiveBufferSize target_0201d3ec
#define GetSendBufferSize target_0201d454
#define FitsChannelPacketSize target_0201f358
/* NAMES END */
typedef unsigned char u8;
extern "C" {
int *GetChannelBuffer(u8 *);
unsigned GetReceiveBufferSize(void *), GetSendBufferSize(void *);
int FitsChannelPacketSize(unsigned, unsigned, unsigned);
}

extern "C" void SelectChannelTransferSize(u8 *s) {
  unsigned best;
  unsigned mode;
  unsigned a;
  unsigned b;
  unsigned n;
  mode = s[0x24];
  best = 0;
  for (n = 2; n <= 512; n += 2) {
    GetChannelBuffer(s)[3] = n;
    GetChannelBuffer(s)[4] = n;
    a = (unsigned short)GetReceiveBufferSize(*(void **)(s + 0x1750));
    b = (unsigned short)GetSendBufferSize(*(void **)(s + 0x1750));
    if (!FitsChannelPacketSize(a, b, mode) || a > 508 || b > 510)
      break;
    best = n;
  }
  GetChannelBuffer(s)[3] = best;
  GetChannelBuffer(s)[4] = best;
}
