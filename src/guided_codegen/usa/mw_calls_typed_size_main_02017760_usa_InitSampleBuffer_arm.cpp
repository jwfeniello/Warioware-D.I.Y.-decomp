struct Stream {
  int state;
  void *allocation;
  unsigned capacity;
  int automatic, format;
  void *data;
  unsigned length, period;
  int active, position, pending;
};
extern "C" {
void target_02017828(Stream *);
void *target_02002730(unsigned, int);
void target_02093e28(void *, unsigned);
void target_02017858(Stream *, void *);
}

extern "C" void main_02017760_usa_InitSampleBuffer(Stream *s, unsigned rate,
                                                   unsigned duration,
                                                   unsigned format,
                                                   void *param) {
  target_02017828(s);
  unsigned bytes;
  switch (format) {
  case 0:
  case 2:
    bytes = 1;
    break;
  default:
    bytes = 2;
    break;
  }
  unsigned size = (((duration + 16) * (bytes * rate) / 1000) + 31) & ~31;
  s->allocation = target_02002730(size, 1);
  s->capacity = size;
  target_02093e28(s->allocation, size);
  s->automatic = param == 0;
  target_02017858(s, param);
  s->format = format;
  s->data = s->allocation;
  s->length = s->capacity;
  s->period = 0x1ff61fe / rate;
  s->active = 1;
  s->position = 0;
  s->pending = 0;
}
