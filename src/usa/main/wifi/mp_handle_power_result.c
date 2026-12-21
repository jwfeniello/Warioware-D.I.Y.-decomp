#include "wwdiy/multiplayer_calls.h"
#include "wwdiy/transfer_calls.h"

/* ---- Local wireless session (CMpMgr) ---- */

/* Handles the callback of the step that powers the wireless hardware on
 * (2 to 3): a failure is fatal. Otherwise it also registers the handler of
 * WM's own indications (Wireless_OnIndication). */
void HandlePowerOnResult(MpMgr *session, const MpWmResult *result)
{
  if (result->errcode != 0) {
    RaiseMpError(session, MP_ERROR_FATAL);
    FailMpStep(session, MP_ANY_STEP);
  } else if ((unsigned short)WM_SetIndCallback(target_0201fc24) != 0) {
    CompleteMpStep(session, MP_ANY_STEP);
    RaiseMpError(session, MP_ERROR_FATAL);
  } else {
    CompleteMpStep(session, MP_ANY_STEP);
  }
}

/* What a session does in MP_STATE_SCANNING with no step to take: starts the
 * next scan when the last one has ended. */
void MpIdleScanning(MpMgr *session)
{
  if (IsMpScanning(session) == 0)
    MpStepStartScan(session);
}

/* What a session does in MP_STATE_CHILD_MP with no step to take. */
void MpIdleChildMp(void)
{
}

/* ---- Virtual functions of the transfer handles ----
 * The vtables are in wwdiy/multiplayer.h. The compiler made one copy of
 * the same destructor for each class: a destructor, and one that also
 * frees the object. */

/* IMpSRHandle's per-frame update; the receivers keep it. */
void UpdateMpSRHandleNothing(void)
{
}

/* CSysRecvHandle's reset: forgets the record it was receiving. */
void ResetMpSysRecvHandle(MpSysRecvHandle *receiver)
{
  ResetMpRecvHandle(&receiver->recv);
  receiver->sequence = 0;
  receiver->recv.base.size = 0;
}

/* CSysSendHandle's reset: forgets the record it was sending. */
void ResetMpSysSendHandle(MpSysSendHandle *sender)
{
  ResetMpSendHandle(&sender->send);
  sender->record = 0;
  sender->sequence = 0;
  sender->send.base.size = 0;
}

/* CMpSimpleRecvHandle: the deleting destructor. */
MpSRHandle *DeleteMpSimpleRecvHandle(MpSRHandle *handle)
{
  DestructMpSRHandleBase(handle);
  OperatorDelete_02002878(handle);
  return handle;
}

/* CMpSimpleRecvHandle's reset: forgets the buffer to receive into. */
void ResetMpSimpleRecvHandle(MpSimpleRecvHandle *receiver)
{
  ResetMpRecvHandle(&receiver->recv);
  receiver->buffer = 0;
  receiver->bufferSize = 0;
  receiver->recv.base.size = 0;
}

/* CMpSimpleRecvHandle: the destructor. */
MpSRHandle *DestructMpSimpleRecvHandle(MpSRHandle *handle)
{
  DestructMpSRHandleBase(handle);
  return handle;
}

/* IMpRecvHandle: the deleting destructor, then the destructor. */
MpSRHandle *DeleteMpRecvHandle(MpSRHandle *handle)
{
  DestructMpSRHandleBase(handle);
  OperatorDelete_02002878(handle);
  return handle;
}

MpSRHandle *DestructMpRecvHandle(MpSRHandle *handle)
{
  DestructMpSRHandleBase(handle);
  return handle;
}

/* CMpSimpleSendHandle: the deleting destructor. */
MpSRHandle *DeleteMpSimpleSendHandle(MpSRHandle *handle)
{
  DestructMpSRHandleBase(handle);
  OperatorDelete_02002878(handle);
  return handle;
}

/* CMpSimpleSendHandle's reset: forgets the data to send. */
void ResetMpSimpleSendHandle(MpSimpleSendHandle *sender)
{
  ResetMpSendHandle(&sender->send);
  sender->data = 0;
  sender->dataSize = 0;
  sender->send.base.size = 0;
}

/* CMpSimpleSendHandle: the destructor. */
MpSRHandle *DestructMpSimpleSendHandle(MpSRHandle *handle)
{
  DestructMpSRHandleBase(handle);
  return handle;
}

/* IMpSendHandle: the deleting destructor, then the destructor. */
MpSRHandle *DeleteMpSendHandle(MpSRHandle *handle)
{
  DestructMpSRHandleBase(handle);
  OperatorDelete_02002878(handle);
  return handle;
}

MpSRHandle *DestructMpSendHandle(MpSRHandle *handle)
{
  DestructMpSRHandleBase(handle);
  return handle;
}

/* CSysSendHandle, then CSysRecvHandle: the deleting destructors. */
MpSRHandle *DeleteMpSysSendHandle(MpSRHandle *handle)
{
  DestructMpSRHandleBase(handle);
  OperatorDelete_02002878(handle);
  return handle;
}

MpSRHandle *DeleteMpSysRecvHandle(MpSRHandle *handle)
{
  DestructMpSRHandleBase(handle);
  OperatorDelete_02002878(handle);
  return handle;
}

/* ---- The Wi-Fi worker ---- */

/* Sets an operation of the worker to its resting state: off and idle. */
void InitTransferOperation(TransferOperation *operation)
{
  operation->enabled = 0;
  operation->started = 0;
  operation->running = 0;
  operation->finishing = 0;
  operation->idle = 1;
}

/* Free a buffer of the worker if there is one and clear the pointer. Four
 * copies, probably one for each type of buffer of a template. */
void FreeWorkerBufferA(TransferWorker *worker, void **buffer)
{
  void *memory = *buffer;

  if (memory != 0) {
    FreeWorkerBuffer(worker, memory);
    *buffer = 0;
  }
}

void FreeWorkerBufferB(TransferWorker *worker, void **buffer)
{
  void *memory = *buffer;

  if (memory != 0) {
    FreeWorkerBuffer(worker, memory);
    *buffer = 0;
  }
}

void FreeWorkerBufferC(TransferWorker *worker, void **buffer)
{
  void *memory = *buffer;

  if (memory != 0) {
    FreeWorkerBuffer(worker, memory);
    *buffer = 0;
  }
}

void FreeWorkerBufferD(TransferWorker *worker, void **buffer)
{
  void *memory = *buffer;

  if (memory != 0) {
    FreeWorkerBuffer(worker, memory);
    *buffer = 0;
  }
}

/* The game wants to leave Nintendo WFC: while connected, asks the player
 * "Is it OK to disconnect ...?". With `ask` 0 it answers yes at once.
 * `ask` is also the argument of the session request (its meaning there is
 * not known). */
void OpenDisconnectDialogue(TransferWorker *worker, int ask)
{
  if (worker->linkState == TRANSFER_LINK_CONNECTED) {
    PushTransferEvent(worker, TRANSFER_EVENT_NOTICE, TRANSFER_NOTICE_ASK_DISCONNECT);
    worker->linkState = TRANSFER_LINK_ASK_DISCONNECT;
    if (ask == 0)
      AnswerTransferEvent(worker, TRANSFER_ANSWER_YES);
    worker->reqStartSessionArg = ask;
  }
}
