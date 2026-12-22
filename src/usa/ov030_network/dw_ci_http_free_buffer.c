#include "wwdiy/dwc_core.h"
#include "wwdiy/decls/main_lib_nitro.h"
#include "wwdiy/decls/ov030_network.h"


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
