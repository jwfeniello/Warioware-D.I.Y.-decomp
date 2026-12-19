/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetHeaderField target_02246ebc
#define DownloadDecodeBase64 target_022490c4
#define DownloadResponseList target_0224a32c
#define str_HTTPSTATUSCODE_0225210c target_0225210c
#define str_returncd_0225211c target_0225211c
/* NAMES END */
typedef unsigned char u8;

#define I32(p, o) (*(int *)((u8 *)(p) + (o)))

typedef void (*DoneCallback)(int, int, int);
typedef void (*FreeFunc)(void *);

extern "C" {
int GetHeaderField(void *, const char *, char **);
int target_0224a74c(const char *, int);
int target_02246fc0(void *, char **);
int target_0224a714(const char *, const char *, int);
int DownloadDecodeBase64(char *, const char *, int);
int target_0224a2ac(void *, u8 *);
int DownloadResponseList(void *, u8 *);
int target_0224a300(void *, u8 *);
void target_0224a5cc(void);
void target_0224a5e0(void);
void target_02246d38(void *);
void target_0224a668(void);
void target_0224a694(void);
extern char str_HTTPSTATUSCODE_0225210c[];
extern char str_returncd_0225211c[];
extern FreeFunc target_022566b4;
extern int target_022566b8;
extern int target_022566b0;
}

// Stack frame layout as retail places it.
struct Frame {
    int value;
    int notify;
    DoneCallback callback;
    char text[4];
    char *body;
    char *header;
};

extern "C" void ov030_02249638_usa_Function(int status, void *conn, u8 *req) {
    int result;
    Frame f;
    f.callback = *(DoneCallback *)(req + 8);
    f.notify = I32(req, 0xc);
    int kind = I32(req, 4);
    f.value = -1;
    switch (status) {
    case 0: {
        if (GetHeaderField(conn, str_HTTPSTATUSCODE_0225210c, &f.header) != 3) {
            result = 3;
            break;
        }
        int code = target_0224a74c(f.header, 3);
        if (code == 0x12e) {
            int found = 0;
            int len = target_02246fc0(conn, &f.body);
            if (len < 0) {
                result = 3;
                break;
            }
            int i = 0;
            while (i < len) {
                int key = i;
                while (f.body[i] != '=' && i < len)
                    i++;
                int keyLen = i - key;
                i++;
                if (keyLen == 8)
                    found = target_0224a714(f.body + key, str_returncd_0225211c, 8) == 0;
                int start = i;
                while (f.body[i] != '&' && f.body[i] != '\r' && f.body[i] != 0 && i < len)
                    i++;
                int valueLen = i - start;
                i++;
                if (found) {
                    if (valueLen == 4) {
                        int n = DownloadDecodeBase64(f.text, f.body + start, valueLen);
                        f.text[n] = 0;
                        f.value = target_0224a74c(f.text, n);
                    }
                    break;
                }
            }
            result = f.value < 0 ? 3 : 5;
            break;
        }
        if (code <= 0 || code != 200) {
            result = 3;
            break;
        }
        switch (kind) {
        case 1:
            result = target_0224a2ac(conn, req) ? 0 : 3;
            break;
        case 2:
            result = DownloadResponseList(conn, req) ? 0 : 3;
            break;
        case 3:
            result = target_0224a300(conn, req) ? 0 : 3;
            break;
        }
        break;
    }
    case 6:
        result = 4;
        break;
    case 8:
        result = 6;
        break;
    default:
        result = 3;
        break;
    }

    switch (kind) {
    case 1:
        break;
    case 2:
        if (I32(req, 0x20) != 0)
            target_022566b4((void *)I32(req, 0x20));
        if (I32(req, 0x1c) != 0)
            target_022566b4((void *)I32(req, 0x1c));
        target_022566b4((void *)I32(req, 0x18));
        break;
    case 3:
        target_022566b4((void *)I32(req, 0x10));
        break;
    }
    target_0224a5cc();
    target_022566b8 = -1;
    target_0224a5e0();
    target_02246d38(conn);
    target_022566b4(req);
    target_0224a668();
    if (result != 0)
        target_022566b0 = result;
    if (f.callback != 0)
        f.callback(kind, result, f.value);
    if (f.notify != 0)
        target_0224a694();
}
