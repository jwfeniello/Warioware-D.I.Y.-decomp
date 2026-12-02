#pragma once
#include "src/guided_codegen/usa/text_direction.h"
extern "C" {
extern u8 target_021a0ad0[], target_021a0a38[];
int target_02009c9c(int), target_0200aa84(u8 *);
void target_02009770(u8 *, int, int, unsigned short, int, int),
    target_0208b098(CharCanvas *, u8 *, int, int, int),
    target_0208b0c4(CharCanvas *, u8 *, int, int, int);
void target_0203734c(TextCanvas *, CharCanvas *, void *, int, int),
    target_0200b8a0(unsigned short, TagCallbackInfo *),
    target_0200bf04(TextCanvas *, int, int, int, const char *, TagCallback,
                    void *),
    target_01ff87cc(u8 *, int, int);
int target_0208a1cc(void *, int, const char *),
    target_0208a158(void *, int, const char *);
}
