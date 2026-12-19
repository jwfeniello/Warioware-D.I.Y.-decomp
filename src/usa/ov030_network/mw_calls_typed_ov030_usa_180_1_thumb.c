/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define aoss_SendMessage ov030_022245f0_usa_typed
#define AOSS_StatusExclusion target_02223d0d
#define aoss_AstsSetInitReq target_02224645
#define aoss_AstsSetSecureReq target_02224789
#define aoss_AstsRestartReq target_02224865
/* NAMES END */

typedef unsigned char u8;

extern int AOSS_StatusExclusion();
extern int aoss_AstsSetInitReq();
extern int aoss_AstsSetSecureReq();
extern int aoss_AstsRestartReq();
extern void target_0207a620();

void  ov030_02224f44_usa_typed(char *a1, char a2, int a3)
{
  *(u8 *)a2 = a3;
  target_0207a620((int)a1, (void *)a2);
}

int  aoss_SendMessage(int a1, unsigned char *a2, int a3, int a4)
{
  switch ( a1 )
  {
    case 0:
      AOSS_StatusExclusion(2);
      return aoss_AstsSetInitReq(a2, a3, a4);
    case 1:
      AOSS_StatusExclusion(3);
      return aoss_AstsSetSecureReq(a2, a3, a4);
    case 2:
      AOSS_StatusExclusion(5);
      return aoss_AstsRestartReq(a2, a3, a4);
    default:
      return -1;
  }
}

