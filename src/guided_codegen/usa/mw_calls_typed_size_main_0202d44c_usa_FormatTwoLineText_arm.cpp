extern "C" {
int target_020011ec(const unsigned char *);
void *target_020ab4f0(void *, const void *, unsigned);
}

extern "C" void main_0202d44c_usa_FormatTwoLineText(const unsigned char *text,
                                                    char *out) {
  int leadA = 0;
  bool seenA = false;
  int leadB = 0;
  int trailA = 0;
  int trailB = 0;
  int lenA = 0;
  int lenB = 0;
  bool seenB = false;
  const unsigned char *p = text;
  for (int i = 0; i < 18; i++) {
    if (*p == ' ') {
      trailA++;
      if (!seenA)
        leadA++;
    } else if (!*p) {
      lenA += 18 - i;
      trailA += 18 - i;
      break;
    } else {
      seenA = 1;
      trailA = 0;
    }
    lenA += target_020011ec(p);
    p += target_020011ec(p);
  }
  for (int i = 0; i < 18; i++) {
    if (*p == ' ') {
      trailB++;
      if (!seenB)
        leadB++;
    } else if (!*p) {
      lenB += 18 - i;
      trailB += 18 - i;
      break;
    } else {
      seenB = 1;
      trailB = 0;
    }
    lenB += target_020011ec(p);
    p += target_020011ec(p);
  }
  if (leadA < leadB && seenA)
    leadB = leadA;
  else if (leadA > leadB && seenB)
    leadA = leadB;
  int a = lenA - leadA - trailA, b = lenB - leadB - trailB;
  if (a < 0)
    a = 0;
  if (b < 0)
    b = 0;
  target_020ab4f0(out, text + leadA, a);
  out[a] = 10;
  target_020ab4f0(out + a + 1, text + lenA + leadB, b);
  out[a + 1 + b] = 0;
}
