/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_WINlGet ov030_0223e804_usa
#define DWCi_MOV_MBP_Start ov030_0223f15c_usa_call
#define DWCi_MOV_MBP_Cancel ov030_0223f708_usa_call
#define DWCi_MOV_MBP_ChangeState ov030_0223fa70_usa
#define DWCi_MOV_MBP_GetState ov030_0223fa84_usa
#define DWCi_MOV_WH_StateInEndParentMP ov030_022402bc_usa_call
#define DWCi_MOV_WH_StateInEndParent ov030_02240340_usa_call
#define DWCi_MOV_WH_StateInEndChildMP ov030_022403dc_usa_call
#define DWCi_MOV_WH_StateInEndChild ov030_02240440_usa_call
#define DWCi_MOV_WH_StateInReset ov030_0224049c_usa_call
#define DWCi_MOVStartDownloadandBootChild ov030_022410c8_usa_call
#define _DWCi_MOV_ReadyMovUserID ov030_02241758_usa_call
#define _DWCi_MOV_EraseFlashData ov030_02241960_usa
#define _DWCi_MOVEnd ov030_02241978_usa_call
#define Parent_InitDataShare ov030_022419e4_usa_call
#define Parent_get_child_data_kind ov030_02241c74_usa_body
#define archive_cbRead ov030_02241f2c_usa_call
#define DWCUtilRomResource_WriteArchive ov030_02241f7c_usa_call
#define DWCi_CELLlGetObj ov030_02242408_usa
#define DWCi_CELLlGetObjNum ov030_02242414_usa
#define DWCi_CELLlGetPosition ov030_02242690_usa_call
#define DWCi_CEINlSetExObj ov030_022427ac_usa_call
#define DWCi_EFFlInit ov030_02242960_usa_call
#define DWCi_EFFlWait ov030_02242be0_usa_call
#define gMoveId target_022557cc
#define DWCi_MOV_WH_SetError target_0223fd4c
#define DWCi_MOV_WH_ChangeSysState target_0223fcd0
#define gDwcUtilFades target_022557e0
#define gMovMbp target_022557c0
#define WM_EndMP target_0209fa44
#define MI_CpuFill8 target_0209561c
#define G2x_SetBlendBrightness_ target_020913f0
#define gDwcUtilWindow target_022557bc
#define MB_StartParentFromIdle target_020a4ce8
#define DWCi_MOV_MBP_RegistFile target_0223f1a4
#define OS_Terminate target_02094ec0
#define MB_EndToIdle target_020a4de4
#define DWCi_MOV_WH_StateOutEndParentMP target_022402ec
#define WM_EndParent target_0209f228
#define DWCi_MOV_WH_StateOutEndParent target_02240368
#define DWCi_MOV_WH_StateOutEndChildMP target_0224040c
#define WM_Disconnect target_0209f5b0
#define DWCi_MOV_WH_StateOutEndChild target_02240478
#define DWCi_MOV_WH_Reset target_02240cc0
#define WM_Reset target_0209f018
#define DWCi_MOV_WH_StateOutReset target_022404cc
#define DWCi_MOV_MBP_StartDownloadAll target_0223f4c8
#define DWCi_MOV_WH_SetJudgeAcceptFunc target_02240bdc
#define dwc_moveid_JudgeConnectableChild target_022419a8
#define DWCi_MOV_WH_GetSystemState target_02240550
#define DWCi_MOV_WH_End target_02240de4
#define CARDi_ReadRom target_0209da1c
#define archive_cbReadRom target_02241f6c
#define DWCi_OBJlFormGx target_022443a0
#define DWCi_CEINlSet target_02242718
#define DWCi_HEAPlAllocEx target_022438b4
#define DWCi_TSKlForm target_02244b80
#define effect_taskWait target_02242c38
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* The retail copies of functions of this file: calls have to name them by address. */
#define DWCi_MOV_MBP_ChangeState_ target_0223fa70
#define Parent_InitDataShare_ target_022419e4
void DWCi_MOV_MBP_ChangeState_(int state);
void Parent_InitDataShare_(void);

/* The button of the dialog that was pushed: enum DialogResult. */
int DWCi_WINlGet(void)
{
    return gDwcUtilWindow->result;
}

/* Offers the child program to the DSs around. */
void DWCi_MOV_MBP_Start(const MbGame *game, u16 channel)
{
    DWCi_MOV_MBP_ChangeState_(MOV_MBP_STATE_ENTRY);
    if (MB_StartParentFromIdle(channel) != 0) {
        DWCi_MOV_MBP_ChangeState_(MOV_MBP_STATE_ERROR);
        return;
    }
    if (DWCi_MOV_MBP_RegistFile(game) == 0) {
        OS_Terminate();
    }
}

void DWCi_MOV_MBP_Cancel(void)
{
    DWCi_MOV_MBP_ChangeState_(MOV_MBP_STATE_CANCEL);
    MB_EndToIdle();
}

void DWCi_MOV_MBP_ChangeState(int state)
{
    gMovMbp->state.state = state;
}

int DWCi_MOV_MBP_GetState(void)
{
    return gMovMbp->state.state;
}

/* The steps that end the wireless again. Each one asks the wireless manager
 * and returns 1; its StateOut... callback goes on when that is done. */
int DWCi_MOV_WH_StateInEndParentMP(void)
{
    int error;

    DWCi_MOV_WH_ChangeSysState(MOV_WH_BUSY);
    error = WM_EndMP(DWCi_MOV_WH_StateOutEndParentMP);
    if (error == WM_ERRCODE_OPERATING)
        return 1;
    DWCi_MOV_WH_SetError(error);
    return 0;
}

int DWCi_MOV_WH_StateInEndParent(void)
{
    int error;

    error = WM_EndParent(DWCi_MOV_WH_StateOutEndParent);
    if (error == WM_ERRCODE_OPERATING)
        return 1;
    DWCi_MOV_WH_SetError(error);
    return 0;
}

int DWCi_MOV_WH_StateInEndChildMP(void)
{
    int error;

    DWCi_MOV_WH_ChangeSysState(MOV_WH_BUSY);
    error = WM_EndMP(DWCi_MOV_WH_StateOutEndChildMP);
    if (error == WM_ERRCODE_OPERATING)
        return 1;
    DWCi_MOV_WH_SetError(error);
    return 0;
}

int DWCi_MOV_WH_StateInEndChild(void)
{
    int error;

    DWCi_MOV_WH_ChangeSysState(MOV_WH_BUSY);
    error = WM_Disconnect(DWCi_MOV_WH_StateOutEndChild, 0);
    if (error == WM_ERRCODE_OPERATING)
        return 1;
    DWCi_MOV_WH_SetError(error);
    DWCi_MOV_WH_Reset();
    return 0;
}

int DWCi_MOV_WH_StateInReset(void)
{
    int error;

    DWCi_MOV_WH_ChangeSysState(MOV_WH_BUSY);
    error = WM_Reset(DWCi_MOV_WH_StateOutReset);
    if (error == WM_ERRCODE_OPERATING)
        return 1;
    DWCi_MOV_WH_SetError(error);
    return 0;
}

/* Sends the child program once the other DS has entered. */
int DWCi_MOVStartDownloadandBootChild(void)
{
    if (gMoveId->state != MOVE_ID_CHILD_ENTERED)
        return 0;
    gMoveId->state = MOVE_ID_SENDING;
    DWCi_MOV_MBP_StartDownloadAll();
    return 1;
}

/* The child program runs on the other DS now: wait for it to connect again,
 * this time to take the user ID. */
void _DWCi_MOV_ReadyMovUserID(void)
{
    Parent_InitDataShare_();
    DWCi_MOV_WH_SetJudgeAcceptFunc(dwc_moveid_JudgeConnectableChild);
    gMoveId->state = MOVE_ID_CONNECT;
}

/* Named after erasing the moved settings, but only goes to the last state. */
void _DWCi_MOV_EraseFlashData(void)
{
    gMoveId->state = MOVE_ID_DONE;
}

/* Ends the wireless once it is idle. */
int _DWCi_MOVEnd(void)
{
    if (DWCi_MOV_WH_GetSystemState() != MOV_WH_IDLE)
        return 0;
    DWCi_MOV_WH_End();
    gMoveId->state = MOVE_ID_READY;
    return 1;
}

/* Clears the frames that the two DSs exchange. */
void Parent_InitDataShare(void)
{
    MI_CpuFill8(gMoveId->received, 0, 0x100);
    MI_CpuFill8(gMoveId, 0, 0x100);
    gMoveId->sendFrameUsed = &gMoveId->sendFrame;
}

/* The code of the other DS's last frame. */
int Parent_get_child_data_kind(void)
{
    return gMoveId->received[1].code;
}

/* How the file system reads the utility's archive: from the card, with a
 * callback at the end. */
int archive_cbRead(FileArchive *archive, void *dest, u32 position, u32 size)
{
    CARDi_ReadRom(-1, position + archive->base, dest, size, archive_cbReadRom, archive, 1);
    return 6;
}

/* Nobody writes to the archive. */
int DWCUtilRomResource_WriteArchive(void)
{
    return 1;
}

OamAttr *DWCi_CELLlGetObj(UtilCell *cell, int index)
{
    return &cell->oam[index];
}

int DWCi_CELLlGetObjNum(UtilCell *cell)
{
    return cell->count;
}

void DWCi_CELLlGetPosition(UtilCell *cell, int index, int *x, int *y)
{
    OamAttr *oam = cell->oam;

    *x = (*(u32 *)&oam[index] & 0x01FF0000) >> 16;
    *y = (u8)*(u32 *)&oam[index];
}

/* Shows cell picture `id` as a single sprite. */
OamAttr *DWCi_CEINlSetExObj(int screen, int id)
{
    OamAttr *oam;

    oam = DWCi_OBJlFormGx(screen);
    DWCi_CEINlSet(screen, id, oam);
    return oam;
}

/* Both screens can fade from now on, all of their planes. */
void DWCi_EFFlInit(void)
{
    gDwcUtilFades = DWCi_HEAPlAllocEx(2 * sizeof(UtilFade), 4);
    G2x_SetBlendBrightness_(REG_BLEND_MAIN, 63, 16);
    G2x_SetBlendBrightness_(REG_BLEND_SUB, 63, 16);
}

/* Counts `length` frames as if a fade were running. Returns 0 while one is. */
int DWCi_EFFlWait(u16 length)
{
    UtilFade *fade;

    fade = gDwcUtilFades;
    if (gDwcUtilFades->active != 0)
        return 0;
    fade->task = DWCi_TSKlForm(TASKS_VBLANK, effect_taskWait, gDwcUtilFades, 200);
    fade->frame = 0;
    fade->length = length;
    fade->active = 1;
    return 1;
}
