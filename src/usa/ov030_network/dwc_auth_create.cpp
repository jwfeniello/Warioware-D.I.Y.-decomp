#include "wwdiy/dwc_core.h"
#include "wwdiy/decls/main_lib_nitro.h"

extern "C" DwcAuth gDwcAuth;
extern "C" char str_ALLOC_DWCauth[];
extern "C" void DWCi_Auth_StartThread();
extern "C" int DWCi_Auth_Start(int);

struct ParamWords {            /* copied as words */
  int words[18];
};

/* Begins to log in at Nintendo's authentication server, in a thread of its
 * own. Returns 0, 2 (no memory, or one runs already) or another error. */
extern "C" int DWC_Auth_Create(AuthParam *param, HttpWork *http) {
  DwcAlloc alloc = param->alloc;
  if (gDwcAuth.work)
    return 2;
  if (!(gDwcAuth.work = (AuthWork *)alloc(str_ALLOC_DWCauth, sizeof(AuthWork))))
    return 2;
  MI_CpuFill8(gDwcAuth.work, 0, sizeof(AuthWork));
  gDwcAuth.work->http = http;
  gDwcAuth.state = 0;
  MI_CpuFill8(&gDwcAuth.work->result, 0, sizeof(AuthResult));
  gDwcAuth.work->result.code = 20100;
  *(ParamWords *)&gDwcAuth.work->param = *(ParamWords *)param;
  gDwcAuth.work->param.inGameNameEnd = 0;
  gDwcAuth.work->param.lastByte_3F = 0;
  gDwcAuth.work->error = DWCi_Auth_Start(1);
  if (gDwcAuth.work->error)
    return gDwcAuth.work->error;
  gDwcAuth.isWfc = 0;
  DWCi_Auth_StartThread();
  return 0;
}
