/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define double2hex main_020a98e4_usa_DoubleToHexString
#define __num2dec target_020b0ed0
#define fabs target_020afb18
#define long2str target_020a939c
#define str_0x0p0 target_020c8330
#define str_INF target_020c8338
#define str_inf target_020c8340
#define str_NAN_020c8350 target_020c8350
#define str_nan target_020c8358
/* NAMES END */
typedef unsigned char u8;

// MSL printf: format a double for %a / %A, writing backwards from buff.
struct PrintFormat {
  u8 justification;
  u8 sign;
  u8 precision_specified;
  u8 alternate_form;
  u8 argument;
  u8 conversion;
  int field_width;
  int precision;
};

struct DecForm {
  char style;
  short digits;
};

struct Decimal {
  signed char sgn;
  char unused;
  short exp;
  u8 length;
  u8 text[36];
};

extern "C" {
void __num2dec(DecForm *, double, Decimal *);
double fabs(double);
char *long2str(long, char *, PrintFormat);
extern const char str_0x0p0[]; // "0x0p0"
extern const char str_INF[]; // "-INF"
extern const char str_inf[]; // "-inf"
extern const char target_020c8348[]; // "INF"
extern const char target_020c834c[]; // "inf"
extern const char str_NAN_020c8350[]; // "-NAN"
extern const char str_nan[]; // "-nan"
extern const char target_020c8360[]; // "NAN"
extern const char target_020c8364[]; // "nan"
}

extern "C" char *double2hex(double num, char *buff,
                                                     PrintFormat format) {
  if (format.precision > 0x1fd)
    return 0;
  DecForm form;
  Decimal dec;
  const char *text;
  int n;
  form.style = 0;
  form.digits = 0x20;
  __num2dec(&form, num, &dec);
  if (fabs(num) == 0.0)
    { text = str_0x0p0; n = 6; goto copy; }
  if (dec.text[0] == 'I') {
    if (dec.sgn) {
      if (format.conversion == 'A')
        { text = str_INF; n = 5; goto copy; }
      { text = str_inf; n = 5; goto copy; }
    }
    if (format.conversion == 'A')
      { text = target_020c8348; n = 4; goto copy; }
    { text = target_020c834c; n = 4; goto copy; }
  }
  if (dec.text[0] == 'N') {
    if (dec.sgn) {
      if (format.conversion == 'A')
        { text = str_NAN_020c8350; n = 5; goto copy; }
      { text = str_nan; n = 5; goto copy; }
    }
    if (format.conversion == 'A')
      { text = target_020c8360; n = 4; goto copy; }
    { text = target_020c8364; n = 4; goto copy; }
  }
  {
    PrintFormat expfmt;
  expfmt.justification = 1;
  expfmt.sign = 1;
  expfmt.precision_specified = 0;
  expfmt.alternate_form = 0;
  expfmt.argument = 0;
  expfmt.field_width = 0;
  expfmt.precision = 1;
  expfmt.conversion = 'd';
  u8 *b = (u8 *)&num;
  for (int i = 0; i < 4; i++) {
    u8 t = b[i];
    b[i] = b[7 - i];
    b[7 - i] = t;
  }
  long exp = (((b[1] << 17) | (b[0] << 25)) >> 21) & 0x7ff;
  char *p = long2str(exp - 0x3ff, buff, expfmt);
  *--p = format.conversion == 'a' ? 'p' : 'P';
  int bit = format.precision * 4 + 11;
  for (int n = format.precision; n >= 1; n--) {
    char c;
    if (bit < 64) {
      int shift = 7 - (bit & 7);
      int v = (u8)(b[bit >> 3] >> shift);
      if ((bit & ~7) != ((bit - 4) & ~7))
        v = (u8)(v | ((b[(bit >> 3) - 1] << 8) >> shift));
      v &= 0xf;
      if (v < 10)
        c = v + '0';
      else if (format.conversion == 'a')
        c = v + 0x57;
      else
        c = v + 0x37;
    } else {
      c = '0';
    }
    *--p = c;
    bit -= 4;
  }
  if (format.precision != 0 || format.alternate_form != 0)
    *--p = '.';
  *--p = '1';
  *--p = format.conversion == 'a' ? 'x' : 'X';
  *--p = '0';
  if (dec.sgn) {
    *--p = '-';
  } else if (format.sign == 1) {
    *--p = '+';
  } else if (format.sign == 2) {
    *--p = ' ';
  }
  return p;
  }
copy:
  char *q = buff - n;
  for (int i = 0; i < n; i++)
    q[i] = text[i];
  return q;
}
