/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitSampleBuffer main_02017760_usa_InitSampleBuffer
#define FreeSampleBuffer target_02017828
#define AllocWithFlags target_02002730
#define DC_FlushRange target_02093e28
#define SetMicSamplingRate target_02017858
/* NAMES END */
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
void FreeSampleBuffer(Stream *);
void *AllocWithFlags(unsigned, int);
void DC_FlushRange(void *, unsigned);
void SetMicSamplingRate(Stream *, void *);
}

extern "C" void InitSampleBuffer(Stream *s, unsigned rate,
                                                   unsigned duration,
                                                   unsigned format,
                                                   void *param) {
  FreeSampleBuffer(s);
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
  s->allocation = AllocWithFlags(size, 1);
  s->capacity = size;
  DC_FlushRange(s->allocation, size);
  s->automatic = param == 0;
  SetMicSamplingRate(s, param);
  s->format = format;
  s->data = s->allocation;
  s->length = s->capacity;
  s->period = 0x1ff61fe / rate;
  s->active = 1;
  s->position = 0;
  s->pending = 0;
}
