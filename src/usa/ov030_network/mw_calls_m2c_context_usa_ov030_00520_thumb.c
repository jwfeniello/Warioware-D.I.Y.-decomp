/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AOSS_Recvfrom ov030_02224ec0_usa_context
#define SOC_RecvFrom target_0207a6cc
#define SOC_SendTo target_0207a780
/* NAMES END */

typedef int s32;
typedef signed char s8;

 SOC_RecvFrom();
 SOC_SendTo();

void AOSS_Recvfrom(s8 *arg0, s32 *arg1, s32 arg2, s32 arg3, s8 *arg4, s32 *arg5) {
    *arg4 = (s8) *arg5;
    SOC_RecvFrom((s32) arg0, (s32) arg1, arg2, arg3, arg4);
}

void ov030_02224f28_usa_context(s8 *arg0, s32 arg1, s32 arg2, s32 arg3, s8 *arg4, s32 arg5) {
    *arg4 = (s8) arg5;
    SOC_SendTo((s32) arg0, arg1, arg2, arg3, arg4);
}

