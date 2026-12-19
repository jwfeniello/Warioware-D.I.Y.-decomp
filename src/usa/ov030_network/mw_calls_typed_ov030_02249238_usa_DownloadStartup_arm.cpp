/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DownloadStartup ov030_02249238_usa_DownloadStartup
#define DWCi_Ndi_encodeBASE64 target_02248fcc
#define DWCi_Ndi_getMacAddress target_0224a6a8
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
extern "C" int DownloadStartup(Alloc alloc, Free release,
                                                  char *url, char *token,
                                                  char *game, char *secret,
                                                  void *callback) {
  target_02256694.alloc = alloc;
  target_02256694.release = release;
  target_02256694.callback = callback;
  target_02256694.error = 0;
  target_02256694.attrs[0] = 0;
  target_02256694.attrs[1] = 0;
  target_02256694.attrs[2] = 0;
  target_02256694.thread = 0;
  target_02256694.index = -1;
  target_02256694.second = 0;
  target_02256694.first = 0;
  DWCi_Ndi_getMacAddress(target_022566d4);
  target_02249614(target_0225671c);
  target_02256694.first = target_022491ec(url);
  if (!target_02256694.first)
    goto mem;
  target_02256694.second = target_022491ec(token);
  if (!target_02256694.second)
    goto mem;
  target_022566c8[DWCi_Ndi_encodeBASE64(target_022566c8, game, 4)] = 0;
  target_02256700[DWCi_Ndi_encodeBASE64(target_02256700, secret, 16)] = 0;
  if (target_0224a5f4() && target_0224a5b0()) {
    if (target_02245930(alloc, release, 10)) {
      target_02256694.thread = target_02249488(target_022566e8);
      target_02256694.active = 1;
      return 1;
    }
    target_0224a5c8();
  }
  target_02256694.release(target_02256694.second);
  target_02256694.release(target_02256694.first);
  target_02256694.error = 8;
  return 0;
mem:
  if (target_02256694.second)
    target_02256694.release(target_02256694.second);
  if (target_02256694.first)
    target_02256694.release(target_02256694.first);
  target_02256694.error = 1;
  return 0;
}
