#pragma once
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord target_020c1478[], target_020bfc00;
extern u8 target_021a0a38[];
u8 *target_02091228();
void target_02037ebc(u8 *, int, int, int, u8 *, u8 *, int),
    target_0200ea20(u8 *, int), target_02005ba4(u8 *, int);
void target_020383e8(u8 *, MemberCallbackRecord, u8 *, MemberCallbackRecord,
                     MemberCallbackRecord, MemberCallbackRecord,
                     MemberCallbackRecord, MemberCallbackRecord,
                     MemberCallbackRecord);
}
