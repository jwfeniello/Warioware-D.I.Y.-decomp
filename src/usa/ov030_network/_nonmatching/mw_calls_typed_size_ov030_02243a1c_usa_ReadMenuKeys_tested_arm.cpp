/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadMenuKeys ov030_02243a1c_usa_ReadMenuKeys
#define ReadMenuKeys_bss_022557f4 target_022557f4
#define InitTaskPools_data_0224f00c target_0224f00c
#define str_NWCUSBAP_0224eed4 target_0224eed4
#define DC_InvalidateRange target_02093df0
#define memcmp target_020a8d1c
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;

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

extern "C" void ReadMenuKeys() {
    u16 keys = ((*(volatile u16 *)0x4000130 | *(volatile u16 *)0x27fffa8) ^ 0x2fff) & 0x2fff;
    Keys *s = target_022557ec[1];
    s->down = (s->held ^ keys) & keys;
    (*(Keys *volatile *)(target_022557ec + 1))->up = (s->held ^ keys) & s->held;
    (*(Keys *volatile *)(target_022557ec + 1))->held = keys;
    s = (*(Keys *volatile *)(target_022557ec + 1));
    s->repeat = s->down;
    u8 *c = ReadMenuKeys_bss_022557f4;
    for (int i = 0; i < 14; i++, c++) {
        u16 mask = 1 << i;
        if (!(keys & mask))
            *c = 0;
        else if (++*c == 40) {
            Keys *t = *(Keys *volatile *)(target_022557ec + 1);
            t->repeat |= mask;
        } else if (*c == 47) {
            Keys *t = *(Keys *volatile *)(target_022557ec + 1);
            t->repeat |= mask;
            *c = 40;
        }
    }
}
