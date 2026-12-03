typedef unsigned char u8;
extern "C" {
extern u8 *target_021a2c50;
extern int target_021a2bac, target_021a2c48;
extern u8 target_021a2760[];
void target_021ea214(u8 *), target_021eae58(u8 *, int),
    target_021eaeac(u8 *, int), target_02039814(u8 *, int),
    target_021e6f48(u8 *, int), target_021e973c(u8 *), target_021e9834(u8 *);
int target_0200c3cc(u8 *, int);
}
struct Bar {
  u8 data[0x114];
};
extern "C" {
extern int target_020c0b60;
extern const u8 target_021fb128[], target_021fb13c[];
extern const signed char target_021fb120[];
void target_0208e9f8(u8 *, int, int, int, int, int), target_0208c368(u8 *, int),
    target_0208c3d0(u8 *, int, int), target_0208c3f0(u8 *, unsigned short),
    target_0200aa2c(u8 *, short);
}
extern "C" int target_020b3f68(int, int);

struct W {
  u8 head[200], image[168];
};

extern "C" void ov018_021ebb68_usa_PlayDrumTrackNote(u8 *s, int seq, int note,
                                                     u8 animate, u8 solo) {
  target_0208e9f8(s + 0x234ac, seq, -1, -1, 6,
                  ((Bar *)target_021a2c50)[target_021a2bac].data[277] * 14 +
                      note);
  if (solo) {
    target_0208c368(s + 0x234ac, 127);
    target_0208c3d0(s + 0x234ac, 65535, 0);
  } else {
    target_0208c368(
        s + 0x234ac,
        target_021fb128[((Bar *)target_021a2c50)[target_021a2bac].data[267]]);
    target_0208c3d0(
        s + 0x234ac, 65535,
        target_021fb120[((Bar *)target_021a2c50)[target_021a2bac].data[272]]);
  }
  int t = target_020c0b60;
  if (t == -1)
    t = 6;
  target_0208c3f0(s + 0x234ac, target_020b3f68((t * 10 + 60) << 8, 120));
  if (animate)
    target_0200aa2c(((W *)(s + 0x1bb3c))[note].image, note + 152);
}
