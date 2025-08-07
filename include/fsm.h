#ifndef FSM_H
#define FSM_H

#include "base.h"

typedef struct {
    FSM_STATE sCurrentState;
    FSM_STATE sPreviousState;
    uint32_t uiStateEntryTime;
    uint32_t uiTimeoutDuration;
    bool bTransactionActive;
} fsm_context_t;

void fsmInit(fsm_context_t* psCtx);
FSM_STATE fsmGetCurrentState(const fsm_context_t* psCtx);

int fsmProcessEvent(fsm_context_t* psCtx, FSM_EVENT sEvent);

void fsmHandleIdle(fsm_context_t* psCtx);
void fsmHandleCard(fsm_context_t* psCtx);
void fsmHandleIsoSend(fsm_context_t* psCtx);
void fsmHandleWaitResp(fsm_context_t* psCtx);
void fsmHandleApproved(fsm_context_t* psCtx);
void fsmHandleDeclined(fsm_context_t* psCtx);
void fsmHandleTimeout(fsm_context_t* psCtx);

bool fsmCheckTimeout(fsm_context_t* psCtx);
void fsmSetTimeout(fsm_context_t* psCtx, uint32_t uiTimeoutMs);

const char* fsmStateToString(FSM_STATE sState);
const char* fsmEventToString(FSM_EVENT sEvent);

#endif // FSM_H 