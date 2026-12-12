/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectNextItem main_0201c9d4_usa_SelectNextItem
#define ComputeChannelMask target_0201c684
#define AreOwnedChannelEntriesReady target_0201b250
#define HasAvailableChannelEntries target_0201b138
#define ClaimChannelEntries target_0201b1b0
#define SetChannelStateActive target_020187e4
#define MemCopyWrapper target_0201856c
/* NAMES END */
typedef unsigned char u8; typedef unsigned int u32;
struct Item;
struct ItemVtbl { void *p0, *p4, *p8, *pc; int (*isActive)(Item *); };
struct Item {
    ItemVtbl *vtbl; int type; u8 pad08[0x0c]; u32 x14; u8 pad18[4]; u32 x1c; u8 pad20[4];
    int x24; int x28; u32 x2c; u32 x30; int x34; u32 x38;
};
#define ITEM(o, i) (((Item **)((u8 *)(o) + 0x15e0))[i])
extern "C" int AreOwnedChannelEntriesReady(u8 *, Item *);
extern "C" int HasAvailableChannelEntries(u8 *, Item *);
extern "C" int ClaimChannelEntries(u8 *, Item *);
extern "C" u32 ComputeChannelMask(u8 *, int, int);
extern "C" void SetChannelStateActive(Item *, int, int, Item *);
extern "C" void MemCopyWrapper(int);

extern "C" Item *SelectNextItem(u8 *self)
{
    for (;;) {
        u8 flags[16];
        Item *sel = 0;
        u32 best = 0, bestDiff = 0;
        int found = 0, found2;
        int i, j;
        for (i = 0; i < 16; i++) {
            Item *it = ITEM(self, i);
            flags[i] = 0;
            if (it == 0) continue;
            if (!it->vtbl->isActive(it)) continue;
            if (it->x14 >= it->x1c) continue;
            if (it->x28 == 0xd || it->x28 == 0xe) { flags[i] = 1; continue; }
            if (it->type == 2) {
                if (AreOwnedChannelEntriesReady(self, it)) flags[i] = 1;
                continue;
            }
            if (self[0x1516] == 0) { flags[i] = 0; continue; }
            int conflict = 0;
            for (j = 0; j < i; j++) {
                Item *o = ITEM(self, j);
                if (o != 0 && o->x28 == it->x28) {
                    u32 a = ComputeChannelMask(self, it->x34, it->x24);
                    o = ITEM(self, j);
                    u32 b = ComputeChannelMask(self, o->x34, o->x24);
                    if (a & b) { conflict = 1; break; }
                }
            }
            if (!conflict) {
                if (HasAvailableChannelEntries(self, it)) flags[i] = 1;
            }
        }
        for (i = 0; i < 16; i++) {
            Item *it = ITEM(self, i);
            if (flags[i]) {
                if (!found || it->x2c < best) { best = it->x2c; found = 1; }
            }
        }
        if (!found) return 0;
        found2 = 0;
        for (i = 0; i < 16; i++) {
            Item *it = ITEM(self, i);
            if (flags[i] && best == it->x2c) {
                if (!found2 || it->x30 - it->x38 < bestDiff) {
                    found2 = 1; sel = it; bestDiff = it->x30 - it->x38;
                }
            }
        }
        if (sel->type != 2) {
            SetChannelStateActive(sel, 16, 1, ITEM(self, 15));
            if (sel->x28 != 0xd && sel->x28 != 0xe) {
                if (!ClaimChannelEntries(self, sel)) MemCopyWrapper(0x105f);
                continue;
            }
        }
        if (bestDiff) {
            for (i = 0; i < 16; i++) {
                Item *it = ITEM(self, i);
                if (flags[i] && best == it->x2c) {
                    it->x38 += bestDiff;
                    if (it->x30 < it->x38) it->x38 = it->x30;
                }
            }
        }
        sel->x38 = 0;
        return sel;
    }
}
