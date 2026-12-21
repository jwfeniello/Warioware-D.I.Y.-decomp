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
