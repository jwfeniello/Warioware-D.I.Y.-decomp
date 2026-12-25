#include "wwdiy/dwc_move.h"

/* A MovMbpState, all of it. */
struct StateWords {
    u16 values[7];
};

/* Starts this DS as a Download Play parent, under its owner's name and
 * favorite color. */
extern "C" void DWCi_MOV_MBP_Init(u32 ggid, u32 tgid)
{
    MbUser user;
    OwnerInfo owner;

    OS_GetOwnerInfo(&owner);
    user.color = owner.favoriteColor;
    user.nameLength = owner.nickNameLength;
    MI_CpuCopy8(owner.nickName, user.name, owner.nickNameLength * 2);
    user.player = 0;
    StateWords state = {0};
    *(StateWords *)&gMovMbp->state = state;
    gMovMbp->mbBufferUsed = gMovMbp->mbBuffer;
    if (MB_Init(gMovMbp->mbBufferUsed, &user, ggid, tgid, 2))
        OS_Terminate();
    MB_SetParentCommSize(0x100, 1);
    MB_CommSetParentStateCallback((void *)dwc_mov_mbp_ParentStateCallback);
    DWCi_MOV_MBP_ChangeState(MOV_MBP_STATE_IDLE);
}
