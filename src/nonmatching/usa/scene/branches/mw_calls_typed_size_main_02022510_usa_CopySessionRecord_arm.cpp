struct Record {
  unsigned value0;
  unsigned value1;
  unsigned value2;
  unsigned value3;
  unsigned value4;
  unsigned value5;
  unsigned value6;
  unsigned value7;
  unsigned value8;
  unsigned value9;
  unsigned short text[26], a, b;
  unsigned flags, mode, index;
  unsigned char active;
};

extern "C" void main_02022510_usa_CopySessionRecord(Record *out,
                                                    const Record *in) {
  out->value0 = in->value0;
  out->value1 = in->value1;
  out->value2 = in->value2;
  out->value3 = in->value3;
  out->value4 = in->value4;
  out->value5 = in->value5;
  out->value6 = in->value6;
  out->value7 = in->value7;
  out->value8 = in->value8;
  out->value9 = in->value9;
  unsigned short *dst = out->text;
  const unsigned short *src = in->text;
  int i = 26;
  do {
    *dst++ = *src++;
  } while (--i);
  out->a = in->a;
  out->b = in->b;
  out->flags = in->flags;
  out->mode = in->mode;
  out->index = in->index;
  out->active = in->active;
}