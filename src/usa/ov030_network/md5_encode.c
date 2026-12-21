#include "wwdiy/dwc_core.h"

extern s32 MY_MD5Init();
extern s32 MY_MD5Update();
extern s32 MY_MD5Final();

/* The MD5 digest of a block. */
void MD5Encode(u8 *digest, const void *data, u32 length) {
    struct {
        u32 words[22];
    } context;

    MY_MD5Init(&context);
    MY_MD5Update(&context, data, length);
    MY_MD5Final(digest, &context);
}
