typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;


extern "C" u32 target_02094b6c(void);
extern "C" void target_02094b80(u32 state);
extern "C" void target_0201856c(int line);
extern "C" int target_020188dc(u8 *item, u32 a, u32 b);
extern "C" u8 *target_0201b4fc(u8 *self, u32 kind);
extern "C" void target_0201c868(u8 *self, u8 *item, int a, u32 b);
extern "C" void target_0201c3ac(u8 *self, u8 *entry);
extern "C" void target_0201c3c8(u8 *self);
extern "C" void target_0201b298(u8 *self, u8 *obj, int a);
extern "C" void target_02019b7c(u8 *self, u8 *obj);
extern "C" u32 target_0201c684(u8 *self, u32 a, u32 b);

struct ScopeTag { int state; ScopeTag() {} ~ScopeTag() {} };
struct Item { char pad[0x18]; u32 f18; char pad2[0x28-0x1c]; u32 kind; };
struct Request { Item *owner; u32 other, key; u8 done, result, pad[2]; };
struct Manager { char pad[0x15e0]; u8 *slots[16]; char gap[16]; u32 count; Request requests[10]; };
struct Obj { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); };

extern "C" void main_0201c4c0_usa_ProcessSendResults(u8 *self) {
    u8 done[10];
    {
        ScopeTag scope;
        u32 s = target_02094b6c();
        u32 i;
        for (i = 0; i < 10; i++)
            done[i] = self[0x1640 + i * 16];
        target_02094b80(s);
    }
    u32 k;
    for (k = 0; k < 10; k++) {
        if (done[k] == 0)
            continue;
        Request *entry = &((Manager *)self)->requests[k];
        Item *item = entry->owner;
        if (item == 0)
            target_0201856c(0xeeb);
        if (item != 0 && target_020188dc((u8 *)item, entry->other, entry->result) != 0) {
            u32 kind = item->kind;
            if (!(kind != 0xd && kind != 0xe)) {
                u8 *msg = *(u8 **)(target_0201b4fc(self, kind) + 0x48);
                if (msg != 0) {
                    u8 t = msg[0];
                    int ok; switch (t) { case 8: case 9: case 10: ok = 1; break; default: ok = 0; break; } if (ok) target_0201c868(self, (u8 *)item, 0xff, item->f18);
                }
            }
        }
        target_0201c3ac(self, (u8 *)entry);
    }
    target_0201c3c8(self);
    for (int j = 0; j < 16; j++) {
        u8 *o = *(u8 **)(self + 0x15e0 + j * 4);
        if (o == 0)
            continue;
        ((Obj *)o)->v3();
        if (o[0x20] != 0) {
            o[0x21] = 1;
            target_0201b298(self, o, 0);
            target_02019b7c(self, o);
        } else if (target_0201c684(self, *(u32 *)(o + 0x34), *(u32 *)(o + 0x24)) == 0) {
            target_0201b298(self, o, 0);
            target_02019b7c(self, o);
        }
    }
}
