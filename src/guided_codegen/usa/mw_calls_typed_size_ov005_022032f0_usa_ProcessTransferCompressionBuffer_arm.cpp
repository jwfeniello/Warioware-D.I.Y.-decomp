/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ProcessTransferCompressionBuffer ov005_022032f0_usa_ProcessTransferCompressionBuffer
#define MemCopyAsm target_020956d8
#define AllocWithFlags target_02002730
#define FreeHeapLocked target_0200274c
#define RegisterGraphicsResourceData target_02095860
#define MI_CompressLZFastImpl target_02095af8
/* NAMES END */
typedef unsigned char u8;
typedef unsigned U;
extern "C" {
void *AllocWithFlags(int, int);
void FreeHeapLocked(void *), MemCopyAsm(const void *, void *, U),
    RegisterGraphicsResourceData(const void *, void *);
U MI_CompressLZFastImpl(const void *, U, void *, void *, int);
}

extern "C" void ProcessTransferCompressionBuffer(u8 *s) {
  U size = *(U *)(s + 0x4b1ac);
  if (size && *(U *)(s + 0x4b1b8)) {
    MemCopyAsm((s + 0x39fb4) + *(U *)(s + 0x4b1b0),
                    *(void **)(s + 0x4b1b4), *(U *)(s + 0x4b1b8));
  } else if (size) {
    void *input = *(void **)(s + 0x4b1a8);
    void *work = AllocWithFlags(0x2400, 0);
    U length = MI_CompressLZFastImpl(input, size, s + 0x39fb4, work, 0);
    if (work)
      FreeHeapLocked(work);
    if (!length || length >= size) {
      length = size;
      MemCopyAsm(input, s + 0x39fb4, size);
    }
    *(U *)(s + 0x4b1b8) = length;
  } else {
    u8 *input = (s + 0x39fb4) + *(U *)(s + 0x4b1b0);
    U needed = *(U *)input >> 8;
    if (*(U *)(s + 0x4b1b8) < needed) {
      *(U *)(s + 0x4b1b8) = 0;
      return;
    }
    RegisterGraphicsResourceData(input, *(void **)(s + 0x4b1b4));
    *(U *)(s + 0x4b1b8) = needed;
  }
}
