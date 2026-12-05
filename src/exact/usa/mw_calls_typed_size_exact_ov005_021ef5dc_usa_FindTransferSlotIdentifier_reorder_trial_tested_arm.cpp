#include "src/guided_codegen/usa/prompt_positions.h"
extern "C"{extern MemberCallbackRecord target_02204fa0[],target_02205fa0[],target_02205e38;void target_021fff34(u8*,int,int,MemberCallbackRecord),target_021fc26c(u8*,MemberCallbackRecord),target_021fcb2c(u8*,int,u8*,u8*),target_020386ec(u8*,u8*,MemberCallbackRecord),target_02005ba4(u8*,int),target_021ff748(u8*,u8),target_021ff5e0(u8*,int,u8*,int);u8* target_021fc8ec(u8*,int);}
struct Field{u8* name;int type;union {int number;u8* data;};int size;};extern "C"{extern u8* target_021a2b90;extern u8 target_02203b20[],target_02203b28[],target_02203b38[],target_02203b44[],target_02203b68[],target_02203b50[],target_02203b8c[],target_02203be0[],target_02203b9c[];int target_020ab570(u8*,u8*),target_0202da58(u8*),target_0202d95c(u8*,u8*);void target_020956d8(u8*,u8*,int);}
extern "C"{extern int target_021a2b80,target_021a2bd0;u8* target_021ed528(u8*,int,int);}

extern "C" void ov005_021ef5dc_usa_FindTransferSlotIdentifier_v5(int count, Field **rows, u8 *s)
{
    int i;
    Field *row;
    int a, b, id, seen;
    u8 *entry;
    if (count < 0 || count > 6)
        return;
    entry = target_021ed528(s, target_021a2b80, target_021a2bd0);
    *entry = 0;
    int bank = target_021a2b80, slot = target_021a2bd0;
    for (i = 0; i < count; i++) {
        row = rows[i];
        a = -1; b = -1; id = 0; seen = 0;
        for (int j = 0; j < 3; j++) {
            u8 *name = row[j].name;
            if (!target_020ab570(name, target_02203b20))
                a = row[j].number;
            if (!target_020ab570(name, target_02203b28))
                b = row[j].number;
            if (!target_020ab570(name, target_02203b38)) {
                id = row[j].number;
                seen = 1;
            }
        }
        if (!seen || a < 0 || b < 0 || a >= 3 || b >= 2)
            continue;
        if (a == bank && b == slot) {
            *(int *)(entry + 4) = id;
            entry[0] = 1;
            break;
        }
    }
}
