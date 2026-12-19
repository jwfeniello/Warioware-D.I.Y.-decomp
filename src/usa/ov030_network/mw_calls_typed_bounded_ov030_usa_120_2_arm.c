/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCs_ClearSendPool ov030_02221b5c_usa_typed_bounded
#define scenesettest_taskAc ov030_0223a6ec_usa_typed_bounded
#define gSendPool target_02253194
#define gDwcUtilTestPage target_0225577c
#define DWC_Free target_02215c0c
#define DWCi_SNDlPlay target_0223d1e0
#define DWC_AC_Process target_0220c4a8
#define DWC_AC_GetStatus target_0220c578
#define DWCi_ICONlEnd target_0222a4a4
#define DWCi_ChangeScene target_0222de28
#define DWCi_SetErrorCode target_0223537c
#define DWCi_SNDlStop target_0223d248
#define DWCi_TSKlDelete target_02244c28
#define DWCUtilAutoConnect_FadeOut target_0223a5fc
/* NAMES END */
#include "wwdiy/dwc_core.h"

typedef struct TestPage {      /* gDwcUtilTestPage */
  u8 connected;
  s32 connecting;              /* 0x04 */
} TestPage;

extern int DWC_AC_Process();
extern int DWC_AC_GetStatus();
extern int DWC_Free();
extern SendPool gSendPool;
extern TestPage gDwcUtilTestPage;
extern void DWCi_ICONlEnd();
extern void DWCi_ChangeScene();
extern void DWCi_SetErrorCode();         /* sets the error to show */
extern void DWCi_SNDlPlay();         /* probably plays a sound */
extern void DWCi_SNDlStop();
extern void DWCi_TSKlDelete();
extern void DWCUtilAutoConnect_FadeOut();

/* Drops all messages that wait to be sent. */
void  DWCs_ClearSendPool()
{
  PooledMessage *message;

  for ( message = gSendPool.first; gSendPool.first != 0; message = gSendPool.first )
  {
    gSendPool.first = message->next;
    DWC_Free(4, message->data, message->size);
    DWC_Free(4, message, 0);
  }
  gSendPool.first = 0;
  gSendPool.size = 0;
}

/* Wi-Fi settings screens: the task of the connection test page. Runs
 * auto-connect; when it ends, notes the error code if it
 * failed and changes the scene. */
void scenesettest_taskAc(int task)
{
  int result;
  int error;

  if ( gDwcUtilTestPage.connecting == 0 || (result = DWC_AC_Process()) != 0 )
  {
    DWCi_ICONlEnd();
    DWCi_SNDlStop();
    if ( gDwcUtilTestPage.connecting != 0 && result > 0 )
    {
      gDwcUtilTestPage.connected = 1;
      DWCi_SNDlPlay(17);
    }
    else
    {
      if ( gDwcUtilTestPage.connecting != 0 )
        error = DWC_AC_GetStatus();
      else
        error = -50199;
      if ( error >= -10 )
        error = -50199;
      DWCi_SetErrorCode(error);
      DWCi_SNDlPlay(18);
    }
    DWCi_ChangeScene(DWCUtilAutoConnect_FadeOut);
    DWCi_TSKlDelete(0, task);
  }
}
