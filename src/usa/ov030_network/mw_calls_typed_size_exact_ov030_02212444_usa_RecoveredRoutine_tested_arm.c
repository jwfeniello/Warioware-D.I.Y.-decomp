/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_Http_GetBase64DecodedResult ov030_02212444_usa_RecoveredRoutine
#define strlen target_020ab40c
#define DecodeBase64 target_022141e4
#define DWC_Http_GetResult target_022123ec
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern s32 strlen();
extern s32 DecodeBase64();
extern char *DWC_Http_GetResult();

/* Decodes a Base64 field of the answer into out, with a 0 behind it if it
 * fits. Returns its length, 0 if it is missing, -1 if it is too long. */
int DWC_Http_GetBase64DecodedResult(HttpWork *http,const char *name,char *out,int outSize)
{
  char *text;
  int textLength;
  unsigned int length;

  text = DWC_Http_GetResult(http,name);
  if (text == 0) {
    return 0;
  }
  textLength = strlen(text);
  length = DecodeBase64(text,textLength,out,outSize);
  if (length == 0xffffffff || length >= (unsigned int)outSize) {
    return length;
  }
  out[length] = 0;
  return length;
}
