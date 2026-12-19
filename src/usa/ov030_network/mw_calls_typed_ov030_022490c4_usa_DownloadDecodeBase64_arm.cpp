/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DownloadDecodeBase64 ov030_022490c4_usa_DownloadDecodeBase64
#define DWCi_Ndi_getMacAddress target_0224a6a8
#define DWCi_Ndi_encodeBASE64 target_02248fcc
/* NAMES END */
typedef unsigned char u8;
typedef void *(*Alloc)(int, int);
typedef void (*Free)(void *);
struct Settings {
  int pad, thread;
  char *second;
  Alloc alloc;
  char *first;
  int active;
  void *callback;
  int error;
  Free release;
  int index;
  char *attrs[3];
};
extern "C" {
extern Settings target_02256694;
extern char target_022566d4[], target_0225671c[], target_022566c8[],
    target_02256700[], target_022566e8[];
void DWCi_Ndi_getMacAddress(char *), target_02249614(char *);
char *target_022491ec(char *);
int DWCi_Ndi_encodeBASE64(char *, char *, int);
int target_0224a5f4(), target_0224a5b0(), target_02245930(Alloc, Free, int),
    target_02249488(char *);
void target_0224a5c8();
int target_02248f04(u8 *, u8 *, int), target_02248f4c(int);
}
extern "C" int DownloadDecodeBase64(signed char *out, u8 *in,
                                                       int remaining) {
  u8 group[5];
  int value;
  int n;
  int total;
  total = 0;
  n = target_02248f04(group, in, 4);
  value = 0;
  while (n > 0 && value >= 0) {
    signed char bytes[3];
    bytes[0] = 0;
    bytes[1] = 0;
    bytes[2] = 0;
    value = target_02248f4c(group[0]);
    if (value >= 0) {
      bytes[0] = value << 2;
      value = target_02248f4c(group[1]);
      if (value >= 0) {
        bytes[0] |= value >> 4;
        bytes[1] = value << 4;
        value = target_02248f4c(group[2]);
        if (value >= 0) {
          bytes[1] |= value >> 2;
          bytes[2] = value << 6;
          value = target_02248f4c(group[3]);
          if (value >= 0)
            bytes[2] |= value;
        }
      }
    }
    for (int i = 0; i < n - 1; i++)
      *out++ = bytes[i];
    in += n;
    total += n - 1;
    remaining -= 4;
    if (remaining <= 0)
      break;
    n = target_02248f04(group, in, 4);
  }
  return total;
}
