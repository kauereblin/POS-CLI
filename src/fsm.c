#include "../include/fsm.h"

static const char* pcStateNames[] = {
    "IDLE",
    "CARD",
    "ISO_SEND",
    "WAIT_RESP",
    "APPROVED",
    "DECLINED",
    "TIMEOUT"
};

static const char* pcEventNames[] = {
    "CARD_INSERTED",
    "ISO_SENT",
    "APPROVED",
    "DECLINED",
    "TIMEOUT",
    "RESET"
};

void fsmInit(fsm_context_t* psCtx)
{
    if (!psCtx)
        return;

    psCtx->sCurrentState = FSM_STATE_IDLE;
    psCtx->sPreviousState = FSM_STATE_IDLE;
    psCtx->uiStateEntryTime = 0;
    psCtx->uiTimeoutDuration = 30000;
    psCtx->bTransactionActive = false;
}

FSM_STATE fsmGetCurrentState(const fsm_context_t* psCtx)
{
    return psCtx ? psCtx->sCurrentState : FSM_STATE_IDLE;
}

static void fsmTransition(fsm_context_t* psCtx, FSM_STATE new_state)
{
    if (!psCtx)
        return;
    
    printf("FSM: %s -> %s\n", fsmStateToString(psCtx->sCurrentState), fsmStateToString(new_state));
    
    psCtx->sPreviousState = psCtx->sCurrentState;
    psCtx->sCurrentState = new_state;
    psCtx->uiStateEntryTime = (uint32_t)time(NULL) * 1000;
}

int fsmProcessEvent(fsm_context_t* psCtx, FSM_EVENT event)
{
    if (!psCtx)
        return -1;

    printf("FSM: Evento %s (Estado: %s)\n", fsmEventToString(event), fsmStateToString(psCtx->sCurrentState));

    switch (psCtx->sCurrentState)
    {
        case FSM_STATE_IDLE:
        {
            if (event == EVENT_CARD_INSERTED)
            {
                fsmTransition(psCtx, FSM_STATE_CARD);
                fsmHandleCard(psCtx);
                return 0;
            }
        }
        break;
            
        case FSM_STATE_CARD:
        {
            if (event == EVENT_ISO_SENT)
            {
                fsmTransition(psCtx, FSM_STATE_ISO_SEND);
                fsmHandleIsoSend(psCtx);

                fsmTransition(psCtx, FSM_STATE_WAIT_RESP);
                fsmHandleWaitResp(psCtx);
                return 0;
            }
            else if (event == EVENT_RESET)
            {
                fsmTransition(psCtx, FSM_STATE_IDLE);
                fsmHandleIdle(psCtx);
                return 0;
            }
        }
        break;
            
        case FSM_STATE_ISO_SEND:
        {
            fsmTransition(psCtx, FSM_STATE_WAIT_RESP);
            fsmHandleWaitResp(psCtx);
            return 0;
        }

        case FSM_STATE_WAIT_RESP:
        {
            if (event == EVENT_APPROVED)
            {
                fsmTransition(psCtx, FSM_STATE_APPROVED);
                fsmHandleApproved(psCtx);

                fsmTransition(psCtx, FSM_STATE_IDLE);
                fsmHandleIdle(psCtx);
                return 0;
            }
            else if (event == EVENT_DECLINED)
            {
                fsmTransition(psCtx, FSM_STATE_DECLINED);
                fsmHandleDeclined(psCtx);

                fsmTransition(psCtx, FSM_STATE_IDLE);
                fsmHandleIdle(psCtx);
                return 0;
            }
            else if (event == EVENT_TIMEOUT)
            {
                fsmTransition(psCtx, FSM_STATE_TIMEOUT);
                fsmHandleTimeout(psCtx);
            
                fsmTransition(psCtx, FSM_STATE_IDLE);
                fsmHandleIdle(psCtx);
                return 0;
            }
        }
        break;
            
        case FSM_STATE_APPROVED:
        {
            if (event == EVENT_RESET)
            {
                fsmTransition(psCtx, FSM_STATE_IDLE);
                fsmHandleIdle(psCtx);
                return 0;
            }
        }
        break;
            
        case FSM_STATE_DECLINED:
        {
            if (event == EVENT_RESET)
            {
                fsmTransition(psCtx, FSM_STATE_IDLE);
                fsmHandleIdle(psCtx);
                return 0;
            }
        }
        break;

        case FSM_STATE_TIMEOUT:
        {
            if (event == EVENT_RESET)
            {
                fsmTransition(psCtx, FSM_STATE_IDLE);
                fsmHandleIdle(psCtx);
                return 0;
            }
        }
        break;
    }
    
    printf("FSM: Evento inválido %s para o Estado %s\n", fsmEventToString(event), fsmStateToString(psCtx->sCurrentState));

    return -1;
}

void fsmHandleIdle(fsm_context_t* psCtx)
{
    if (!psCtx)
        return;
    
    psCtx->bTransactionActive = false;

    printf("FSM: Estado Idle\n");
}

void fsmHandleCard(fsm_context_t* psCtx)
{
    if (!psCtx)
        return;
    
    psCtx->bTransactionActive = true;

    printf("FSM: Catão inserido, preparando transação\n");
}

void fsmHandleIsoSend(fsm_context_t* psCtx)
{
    if (!psCtx)
        return;
    
    printf("FSM: Enviando mensagem ISO\n");
}

void fsmHandleWaitResp(fsm_context_t* psCtx)
{
    if (!psCtx)
        return;
    
    printf("FSM: Aguardando resposta da rede (timeout: %u ms)\n", psCtx->uiTimeoutDuration);
}

void fsmHandleApproved(fsm_context_t* psCtx)
{
    if (!psCtx)
        return;
    
    printf("FSM: Transação APROVADA\n");
    printf("\n=== RECIBO ===\n");
    printf("Status: APPROVED\n");
    printf("Por favor, remova seu cartão\n");
    printf("================\n");
}

void fsmHandleDeclined(fsm_context_t* psCtx)
{
    if (!psCtx)
        return;
    
    printf("FSM: Transação NEGADA\n");
    printf("\n=== ERRO ===\n");
    printf("Status: DECLINED\n");
    printf("Por favor, contate seu banco\n");
    printf("=============\n");
}

void fsmHandleTimeout(fsm_context_t* psCtx)
{
    if (!psCtx)
        return;
    
    printf("FSM: Tempo esgotado transação\n");
    printf("\n=== TEMPO ESGOTADO ===\n");
    printf("Status: TIMEOUT\n");
    printf("Rede indisponível\n");
    printf("Transação revertida\n");
    printf("==================\n");
}

bool fsmCheckTimeout(fsm_context_t* psCtx)
{
    if (!psCtx || psCtx->uiStateEntryTime == 0)
        return false;
    
    uint32_t uiCurrentTime = (uint32_t)time(NULL) * 1000;
    return (uiCurrentTime - psCtx->uiStateEntryTime) > psCtx->uiTimeoutDuration;
}

void fsmSetTimeout(fsm_context_t* psCtx, uint32_t uiTimeoutMs)
{
    if (psCtx)
        psCtx->uiTimeoutDuration = uiTimeoutMs;
}

const char* fsmStateToString(FSM_STATE state)
{
    if (state >= 0 && state < sizeof(pcStateNames) / sizeof(pcStateNames[0]))
        return pcStateNames[state];
    
    return "UNKNOWN";
}

const char* fsmEventToString(FSM_EVENT event)
{
    if (event >= 0 && event < sizeof(pcEventNames) / sizeof(pcEventNames[0]))
        return pcEventNames[event];
    
    return "UNKNOWN";
}