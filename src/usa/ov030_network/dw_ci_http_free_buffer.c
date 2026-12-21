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
