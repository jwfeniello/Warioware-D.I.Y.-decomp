/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScanWait ov030_0223e24c_usa_ScanWait
#define memcmp target_020a8d1c
#define str_NWCUSBAP_0224eed4 target_0224eed4
#define DC_InvalidateRange target_02093df0
#define InitTaskPools_data_0224f00c target_0224f00c
#define ReadMenuKeys_bss_022557f4 target_022557f4
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef void (*Callback)(int);

struct TaskPool {
    void *storage, *queue, *list;
    u8 first[20], last[20];
    int count;
    u8 active, pad[3];
    void *items;
};

struct Keys {
    u8 pad[48];
    u16 held, down, repeat, up;
};

extern "C" {
extern TaskPool *target_02255848;
extern u8 InitTaskPools_data_0224f00c[], ReadMenuKeys_bss_022557f4[], *target_022557b8, str_NWCUSBAP_0224eed4[];
extern Keys *target_022557ec[];
void *target_022438b4(int, int), *target_02242854(int, void *, int), *target_02242820(int),
    *target_022441c0();
void target_02244280(void *, void *), target_02244270(void *, void *),
    DC_InvalidateRange(void *, int);
int memcmp(void *, void *, int);
}

extern "C" void ScanWait(u8 *scan) {
    u8 *s = target_022557b8;
    if (s[0x1b95]) {
        Callback cb = *(Callback *)(s + 0x1370);
        if (cb)
            cb(s[0x1b95]);
        return;
    }
    DC_InvalidateRange(s + 0xf00, 1024);
    int count = *(u16 *)(scan + 14);
    if (count <= 0)
        return;
    s = *(u8 *volatile *)&target_022557b8;
    int i = 0;
    do {
        u8 *r = *(u8 **)(scan + 16 + i * 4);
        if (!memcmp(r + 12, str_NWCUSBAP_0224eed4, 8) && (r[0x15] & 1)) {
            u8 *entry = s + 0x1300;
            int j = 0;
            do {
                if (!memcmp(r + 4, entry, 6)) {
                    if (!(s + j * 7)[0x1306]) {
                        Callback cb = *(Callback *)(s + 0x1370);
                        if (cb)
                            cb(1);
                        else
                            s[0x1b95] = 1;
                        return;
                    }
                    break;
                }
                j++;
                entry += 7;
            } while (j < 16);
        }
        i++;
    } while (i < count);
}
