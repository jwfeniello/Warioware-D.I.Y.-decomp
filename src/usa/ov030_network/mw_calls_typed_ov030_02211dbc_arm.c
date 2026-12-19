/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define str_FREE_buf_buffer target_0224f604
#define MI_CpuFill8 target_0209561c
#define DWCi_Http_FreeBuffer ov030_02211dbc_usa_ast
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern char str_FREE_buf_buffer[];
extern void MI_CpuFill8();

void DWCi_Http_FreeBuffer(HttpWork *http, HttpBuffer *buffer)
{
  DwcFree release;

  release = http->param.release;
  if (buffer->base != 0)
  {
    release(str_FREE_buf_buffer, buffer->base, 0);
  }
  MI_CpuFill8(buffer, 0, sizeof(HttpBuffer));
  return;
}
