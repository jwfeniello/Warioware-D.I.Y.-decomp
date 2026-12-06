typedef unsigned char u8;

class Receiver;
typedef void (Receiver::*Callback)(void *);

struct Cell { u8 b[3]; };
struct Big { u8 d[0x170]; };
struct Small { u8 d[0x28]; };


extern "C" {
extern u8 target_020c0544[];
extern u8 target_020c0588[];
extern u8 target_020c1bf0[];
extern u8 target_021a0a38[];
u8 *target_020b6384(void *, void *, void *, int);
void target_0200aa2c(void *, int);
void target_02005ba4(void *, int);
int target_0203ce5c(void *, void *);
void target_0203c8e4(void *, int);
void target_01ff82f0(void *, int, int);
void target_0203c3c8(void *, void *, int, int, void *, void *, void *, int);
void target_0203c970(void *);
}

#define IDX (*(int *)(obj + 0xb4dc))
#define CELLS ((Cell *)(obj + 0xb4e0))

#pragma always_inline on
static inline bool IsBlank(u8 *obj, Cell *c) { return target_0203ce5c(obj, c) == 0; }

extern "C" void main_0203ba8c_usa_Function(u8 *obj, u8 *source) {
    if (source)
        source = target_020b6384(source, target_020c0544, target_020c0588, -1);
    target_0200aa2c(source + 0xc8, 0x13);
    target_02005ba4(obj + 0x6d8, 0x14);
    if (IDX == 0 && CELLS[IDX].b[0] == 0)
        return;
    if (!IsBlank(obj, &CELLS[IDX])) {
        if (IDX >= 1) {
            IDX = IDX - 1;
            target_0203c8e4(obj, 0);
        }
    }
    for (int i = 0; i < 3; i++)
        (obj + IDX * 3)[0xb4e0 + i] = 0;
    void *local = target_020c1bf0;
    target_01ff82f0(((Small *)(obj + 0x138))[IDX].d, 2, 2);
    target_0203c3c8(obj, ((Big *)(obj + 0x7870))[IDX].d, 1, 0, ((Small *)(obj + 0x138))[IDX].d, target_021a0a38, &local, 1);
    Receiver *target = *(Receiver **)(obj + 0x58);
    if (target != 0 && *(Callback *)(obj + 0xb640) != 0)
        (target->*(*(Callback *)(obj + 0xb640)))(obj);
    target_0203c970(obj);
}
