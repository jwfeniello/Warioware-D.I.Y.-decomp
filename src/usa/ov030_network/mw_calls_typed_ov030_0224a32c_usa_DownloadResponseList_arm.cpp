/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DownloadResponseList ov030_0224a32c_usa_DownloadResponseList
#define str_Content_Length_022521b8 target_022521b8
#define GetHeaderField target_02246ebc
#define DownloadDecodeBase64 target_022490c4
/* NAMES END */
typedef unsigned char u8;
struct Entry {
  char name[33];
  char pad;
  unsigned short description[51];
  char attr1[11], attr2[11], attr3[11];
  char spare[3];
  int size;
};
struct Request {
  int pad[4];
  Entry *entries;
  int count;
};
extern "C" {
extern char str_Content_Length_022521b8[];
void target_0224a720(void *, int);
int GetHeaderField(void *, char *, char **), target_02246fc0(void *, char **),
    target_0224a74c(char *, int);
void target_0224a734(void *, char *, int);
unsigned target_02248fa4(int);
int DownloadDecodeBase64(void *, char *, int);
}
extern "C" int DownloadResponseList(void *res,
                                                       Request *req) {
  char *body, *header;
  int ok = 0;
  target_0224a720(req->entries, req->count * sizeof(Entry));
  if (GetHeaderField(res, str_Content_Length_022521b8, &header) > 0 && header[0] == '0' &&
      !header[1])
    return 1;
  int length = target_02246fc0(res, &body);
  if (length > 0) {
    int pos = 0;
    for (int row = 0; row < req->count; row++) {
      if (pos >= length) {
        ok = 1;
        break;
      }
      int field;
      int start;
      int cr;
      Entry *e;
      e = &req->entries[row];
      field = 0;
      start = pos;
      cr = 0;
      ok = 0;
      for (; pos < length; pos++) {
        if (body[pos] == 13) {
          cr = 1;
          continue;
        }
        if (cr) {
          if (body[pos] == 10) {
            if (field == 5) {
              int n = (pos - 1) - start;
              if (n > 8)
                goto done;
              int size = target_0224a74c(body + start, n);
              if (size < 0)
                goto done;
              e->size = size;
            }
            ++pos;
            ok = field >= 5;
            break;
          }
        } else if (body[pos] == 9) {
          switch (field) {
          case 0:
            if ((unsigned)(pos - start) > 32)
              goto done;
            target_0224a734(e->name, body + start, (pos - start));
            break;
          case 1:
            if (target_02248fa4((pos - start)) > 102)
              goto done;
            DownloadDecodeBase64(e->description, body + start, (pos - start));
            e->description[50] = 0;
            break;
          case 2:
            if ((unsigned)(pos - start) > 10)
              goto done;
            target_0224a734(e->attr1, body + start, (pos - start));
            break;
          case 3:
            if ((unsigned)(pos - start) > 10)
              goto done;
            target_0224a734(e->attr2, body + start, (pos - start));
            break;
          case 4:
            if ((unsigned)(pos - start) > 10)
              goto done;
            target_0224a734(e->attr3, body + start, (pos - start));
            break;
          case 5:
            if ((pos - start) > 8)
              goto done;
            {
              int size = target_0224a74c(body + start, (pos - start));
              if (size < 0)
                goto done;
              e->size = size;
            }
            break;
          }
          ++field;
          start = pos + 1;
        }
        cr = 0;
      }
    }
  }
done:
  return ok;
}
