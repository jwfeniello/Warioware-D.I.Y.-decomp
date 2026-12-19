/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_MOV_MBP_Init ov030_0223f03c_usa_StartOwnerBroadcast
#define gMovMbp target_022557c0
#define OS_GetOwnerInfo target_02094ca8
#define MI_CpuCopy8 target_020956d8
#define MB_Init target_020a4744
#define OS_Terminate target_02094ec0
#define MB_SetParentCommSize target_020a4998
#define MB_CommSetParentStateCallback target_020a0b04
#define dwc_mov_mbp_ParentStateCallback target_0223f74c
#define DWCi_MOV_MBP_ChangeState target_0223fa70
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* Starts this DS as a Download Play parent, under its owner's name and
 * favorite color. */
extern "C" void DWCi_MOV_MBP_Init(u32 ggid, u32 tgid)
{
    struct Words {
        u16 values[7];
    } state; /* a MovMbpState */
    MbUser user;
    OwnerInfo owner;
    OS_GetOwnerInfo(&owner);
    user.colorAndPlayer = (user.colorAndPlayer & ~0xf) | (owner.favoriteColor & 0xf);
    user.nameLength = owner.nickNameLength;
    MI_CpuCopy8(owner.nickName, user.name, owner.nickNameLength * 2);
    user.colorAndPlayer &= ~0xf0;
    MovMbpWork *work = gMovMbp;
    for (int i = 0; i < 7; ++i)
        state.values[i] = 0;
    *(Words *)&work->state = state;
    work->mbBufferUsed = work->mbBuffer;
    if (MB_Init(gMovMbp->mbBufferUsed, &user, ggid, tgid, 2))
        OS_Terminate();
    MB_SetParentCommSize(0x100, 1);
    MB_CommSetParentStateCallback((void *)dwc_mov_mbp_ParentStateCallback);
    DWCi_MOV_MBP_ChangeState(MOV_MBP_STATE_IDLE);
}
