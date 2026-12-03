typedef unsigned char u8;
typedef unsigned U;
extern "C" {
void *target_02002730(int, int);
void target_0200274c(void *), target_020956d8(const void *, void *, U),
    target_02095860(const void *, void *);
U target_02095af8(const void *, U, void *, void *, int);
}

extern "C" void ov005_022032f0_usa_ProcessTransferCompressionBuffer(u8 *s) {
  U size = *(U *)(s + 0x4b1ac);
  if (size && *(U *)(s + 0x4b1b8)) {
    target_020956d8((s + 0x39fb4) + *(U *)(s + 0x4b1b0),
                    *(void **)(s + 0x4b1b4), *(U *)(s + 0x4b1b8));
  } else if (size) {
    void *input = *(void **)(s + 0x4b1a8);
    void *work = target_02002730(0x2400, 0);
    U length = target_02095af8(input, size, s + 0x39fb4, work, 0);
    if (work)
      target_0200274c(work);
    if (!length || length >= size) {
      length = size;
      target_020956d8(input, s + 0x39fb4, size);
    }
    *(U *)(s + 0x4b1b8) = length;
  } else {
    u8 *input = (s + 0x39fb4) + *(U *)(s + 0x4b1b0);
    U needed = *(U *)input >> 8;
    if (*(U *)(s + 0x4b1b8) < needed) {
      *(U *)(s + 0x4b1b8) = 0;
      return;
    }
    target_02095860(input, *(void **)(s + 0x4b1b4));
    *(U *)(s + 0x4b1b8) = needed;
  }
}
