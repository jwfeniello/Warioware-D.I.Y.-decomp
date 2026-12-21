/* SOCL: the thread of a command pipe. */
#include "wwdiy/net_stack.h"

extern "C" void OS_ReadMessage(void *, SoclCommand **, int);
extern "C" u32 OS_DisableInterrupts(void);
extern "C" void OS_DisableScheduler(void);
extern "C" void OS_ReceiveMessage(void *, int, int);
extern "C" void OS_SendMessage(void *, s32, int);
extern "C" void SOCLi_FreeCommandPacket(SoclCommand *);
extern "C" void OS_EnableScheduler(void);
extern "C" void OS_RestoreInterrupts(u32);

/* Carries out the commands of the queue until a NULL one ends the thread. A
 * command stays in the queue while it runs, so the queue shows the pipe is
 * busy. The result goes to the socket and to who waits for it. Draft: differs
 * from retail in the epilogue (0x02078778). */
extern "C" void SOCLi_CommandPacketHandler(void *queue)
{
    SoclCommand *message;
    for (;;) {
        s32 result;
        u32 irq;
        SoclCommand *command;
        OS_ReadMessage(queue, &message, 1);
        command = message;
        if (command == 0)
            return;
        result = command->callback(command);
        irq = OS_DisableInterrupts();
        OS_DisableScheduler();
        OS_ReceiveMessage(queue, 0, 0);
        if (command->socket)
            command->socket->result = result;
        if (command->replyQueue)
            OS_SendMessage(command->replyQueue, result, 0);
        SOCLi_FreeCommandPacket(command);
        OS_EnableScheduler();
        OS_RestoreInterrupts(irq);
    }
}
