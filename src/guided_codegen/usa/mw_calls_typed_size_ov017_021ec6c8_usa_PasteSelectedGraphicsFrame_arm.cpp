#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern u8 target_021cad24[];
extern int target_021a2c8c, target_021a2c88, target_021a2bcc;
extern MemberCallbackRecord target_02202600[];
u8 *target_02031498(u8 *, int, int, int);
int target_021f5de8(u8 *);
void target_02005ba4(u8 *, int), target_02037bd4(u8 *, u8 *, int, int, int),
    target_02012198(u8 *, int, int, int, int), target_021f1d0c(u8 *),
    target_021f1a80(u8 *), target_01ff8bc4(u8 *, u8 *),
    target_02012c1c(u8 *, u8 *), target_02013a84(u8 *, int, int, int, int, int),
    target_021f3434(u8 *);
}

extern "C" void ov017_021ec6c8_usa_PasteSelectedGraphicsFrame(u8 *s,
                                                              u8 *button) {
  if (target_021a2c8c == (*(int *)(s + 0x1cdbc)) &&
      target_021a2c88 == (*(int *)(s + 0x1cdc0))) {
    target_02005ba4(s + 0x2b64, 3);
    return;
  }
  target_02037bd4(s, button, 0, 1, 0);
  target_02012198(s + 0x1be28, 2, 16, 16, 1);
  MemberCallbackRecord cb = target_02202600[73];
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 0x1bedc) = cb;
  target_021f1d0c(s);
  target_021f1a80(s);
  if (!(target_021a2c8c == (*(int *)(s + 0x1cdbc)) &&
        target_021a2c88 == (*(int *)(s + 0x1cdc0)))) {
    target_01ff8bc4(
        (s + 0x1ce40 + (target_021a2c88) * 256 + (*(int *)(s + 0x1dd40)) * 128),
        target_02031498(*(u8 **)(target_021cad24 + 0xb2c), target_021a2bcc,
                        (*(int *)(s + 0x1cdbc)), (*(int *)(s + 0x1cdc0))));
    target_02012c1c(s + 0x1d6c0 + target_021a2c88 * 128,
                    (s + 0x1ce40 + (target_021a2c88) * 256 +
                     (*(int *)(s + 0x1dd40)) * 128));
    if ((*(int *)(s + 0x1cd94)) == 5 && *(short *)(s + 0x5a26) == 1)
      target_02013a84((s + 0x1ce40 + ((*(int *)(s + 0x1ddb0))) * 256 +
                       (*(int *)(s + 0x1dd40)) * 128),
                      (*(int *)(s + 0x1ddb4)), (*(int *)(s + 0x1ddb8)),
                      (*(int *)(s + 0x1ddbc)), (*(int *)(s + 0x1ddc0)),
                      target_021f5de8(s));
  }
  target_021f3434(s);
}
