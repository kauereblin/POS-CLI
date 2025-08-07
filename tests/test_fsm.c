#include "../include/fsm.h"

#define TEST_FSM

#ifdef _WIN32
#include <windows.h>
#define sleep(ms) Sleep(ms * 1000)
#else
#include <unistd.h>
#endif

typedef struct {
    FSM_STATE sInitialState;
    FSM_EVENT sEvent;
    FSM_STATE sExpectedState;
    bool bShouldSucceed;
    const char* pcDescription;
} fsm_test_case_t;

static const fsm_test_case_t psFsmTests[] = {
    {FSM_STATE_IDLE, EVENT_CARD_INSERTED, FSM_STATE_CARD, true, "IDLE -> CARD (inserção de cartão)"},

    {FSM_STATE_CARD, EVENT_ISO_SENT, FSM_STATE_WAIT_RESP, true, "CARD -> WAIT_RESP (envio ISO)"},
    {FSM_STATE_CARD, EVENT_RESET, FSM_STATE_IDLE, true, "CARD -> IDLE (reset)"},
    
    {FSM_STATE_WAIT_RESP, EVENT_APPROVED, FSM_STATE_IDLE, true, "WAIT_RESP -> IDLE (aprovado)"},
    {FSM_STATE_WAIT_RESP, EVENT_DECLINED, FSM_STATE_IDLE, true, "WAIT_RESP -> IDLE (rejeitado)"},
    {FSM_STATE_WAIT_RESP, EVENT_TIMEOUT, FSM_STATE_IDLE, true, "WAIT_RESP -> IDLE (timeout)"},

    {FSM_STATE_APPROVED, EVENT_RESET, FSM_STATE_IDLE, true, "APPROVED -> IDLE (reset)"},
    {FSM_STATE_DECLINED, EVENT_RESET, FSM_STATE_IDLE, true, "DECLINED -> IDLE (reset)"},
    {FSM_STATE_TIMEOUT, EVENT_RESET, FSM_STATE_IDLE, true, "TIMEOUT -> IDLE (reset)"},

    {FSM_STATE_IDLE, EVENT_APPROVED, FSM_STATE_IDLE, false, "IDLE -> APPROVED (inválido)"},
    {FSM_STATE_IDLE, EVENT_DECLINED, FSM_STATE_IDLE, false, "IDLE -> DECLINED (inválido)"},
    {FSM_STATE_IDLE, EVENT_TIMEOUT, FSM_STATE_IDLE, false, "IDLE -> TIMEOUT (inválido)"},
    {FSM_STATE_IDLE, EVENT_ISO_SENT, FSM_STATE_IDLE, false, "IDLE -> ISO_SENT (inválido)"},

    {FSM_STATE_CARD, EVENT_APPROVED, FSM_STATE_CARD, false, "CARD -> APPROVED (inválido)"},
    {FSM_STATE_CARD, EVENT_DECLINED, FSM_STATE_CARD, false, "CARD -> DECLINED (inválido)"},
    {FSM_STATE_CARD, EVENT_TIMEOUT, FSM_STATE_CARD, false, "CARD -> TIMEOUT (inválido)"},
    {FSM_STATE_CARD, EVENT_CARD_INSERTED, FSM_STATE_CARD, false, "CARD -> CARD_INSERTED (inválido)"},
    
    {FSM_STATE_WAIT_RESP, EVENT_CARD_INSERTED, FSM_STATE_WAIT_RESP, false, "WAIT_RESP -> CARD_INSERTED (inválido)"},
    {FSM_STATE_WAIT_RESP, EVENT_ISO_SENT, FSM_STATE_WAIT_RESP, false, "WAIT_RESP -> ISO_SENT (inválido)"},
    {FSM_STATE_WAIT_RESP, EVENT_RESET, FSM_STATE_WAIT_RESP, false, "WAIT_RESP -> RESET (inválido)"},

    {FSM_STATE_APPROVED, EVENT_CARD_INSERTED, FSM_STATE_APPROVED, false, "APPROVED -> CARD_INSERTED (inválido)"},
    {FSM_STATE_APPROVED, EVENT_ISO_SENT, FSM_STATE_APPROVED, false, "APPROVED -> ISO_SENT (inválido)"},
    {FSM_STATE_APPROVED, EVENT_APPROVED, FSM_STATE_APPROVED, false, "APPROVED -> APPROVED (inválido)"},
    {FSM_STATE_APPROVED, EVENT_DECLINED, FSM_STATE_APPROVED, false, "APPROVED -> DECLINED (inválido)"},
    {FSM_STATE_APPROVED, EVENT_TIMEOUT, FSM_STATE_APPROVED, false, "APPROVED -> TIMEOUT (inválido)"},

    {FSM_STATE_DECLINED, EVENT_CARD_INSERTED, FSM_STATE_DECLINED, false, "DECLINED -> CARD_INSERTED (inválido)"},
    {FSM_STATE_DECLINED, EVENT_ISO_SENT, FSM_STATE_DECLINED, false, "DECLINED -> ISO_SENT (inválido)"},
    {FSM_STATE_DECLINED, EVENT_APPROVED, FSM_STATE_DECLINED, false, "DECLINED -> APPROVED (inválido)"},
    {FSM_STATE_DECLINED, EVENT_DECLINED, FSM_STATE_DECLINED, false, "DECLINED -> DECLINED (inválido)"},
    {FSM_STATE_DECLINED, EVENT_TIMEOUT, FSM_STATE_DECLINED, false, "DECLINED -> TIMEOUT (inválido)"},

    {FSM_STATE_TIMEOUT, EVENT_CARD_INSERTED, FSM_STATE_TIMEOUT, false, "TIMEOUT -> CARD_INSERTED (inválido)"},
    {FSM_STATE_TIMEOUT, EVENT_ISO_SENT, FSM_STATE_TIMEOUT, false, "TIMEOUT -> ISO_SENT (inválido)"},
    {FSM_STATE_TIMEOUT, EVENT_APPROVED, FSM_STATE_TIMEOUT, false, "TIMEOUT -> APPROVED (inválido)"},
    {FSM_STATE_TIMEOUT, EVENT_DECLINED, FSM_STATE_TIMEOUT, false, "TIMEOUT -> DECLINED (inválido)"},
    {FSM_STATE_TIMEOUT, EVENT_TIMEOUT, FSM_STATE_TIMEOUT, false, "TIMEOUT -> TIMEOUT (inválido)"}
};

int main()
{
    printf("Executando Testes de Transições de Estado da FSM...\n");
    printf("==================================================\n\n");

    int iTotal = 0;
    int iPassed = 0;
    int iFailed = 0;

    printf("Testes de Transições de Estado:\n");
    printf("--------------------------------\n");
    
    for (size_t idxTest = 0; idxTest < sizeof(psFsmTests) / sizeof(psFsmTests[0]); idxTest++)
    {
        const fsm_test_case_t* psTest = &psFsmTests[idxTest];
        iTotal++;

        fsm_context_t sFsmCtx;
        fsmInit(&sFsmCtx);

        sFsmCtx.sCurrentState = psTest->sInitialState;

        int iResult = fsmProcessEvent(&sFsmCtx, psTest->sEvent);
        FSM_STATE sFinalState = fsmGetCurrentState(&sFsmCtx);

        bool bSuccess = (iResult == 0);
        bool bExpectedSuccess = psTest->bShouldSucceed;
        bool bCorrectState = (sFinalState == psTest->sExpectedState);

        if ((bSuccess == bExpectedSuccess) && bCorrectState)
        {
            printf("[PASS] %s -> %s (Estado: %s) - %s\n", 
                   fsmStateToString(psTest->sInitialState),
                   fsmEventToString(psTest->sEvent),
                   fsmStateToString(sFinalState),
                   psTest->pcDescription);
            iPassed++;
        }
        else
        {
            printf("[FAIL] %s -> %s (Estado: %s, Esperado: %s, Sucesso: %s) - %s\n", 
                   fsmStateToString(psTest->sInitialState),
                   fsmEventToString(psTest->sEvent),
                   fsmStateToString(sFinalState),
                   fsmStateToString(psTest->sExpectedState),
                   bSuccess ? "SIM" : "NÃO",
                   psTest->pcDescription);
            iFailed++;
        }
    }

    {
      printf("\nTestes de Inicialização da FSM:\n");
      printf("--------------------------------\n");
      iTotal++;
      fsm_context_t sFsmCtx;
      fsmInit(&sFsmCtx);
      if (fsmGetCurrentState(&sFsmCtx) == FSM_STATE_IDLE)
      {
          printf("[PASS] Estado inicial é IDLE\n");
          iPassed++;
      }
      else
      {
          printf("[FAIL] Estado inicial deveria ser IDLE (é %s)\n", fsmStateToString(fsmGetCurrentState(&sFsmCtx)));
          iFailed++;
      }
    }

    {
      printf("\nTeste de Fluxo Completo de Transação:\n");
      printf("--------------------------------------\n");
      
      iTotal++;
      fsm_context_t sTransactionCtx;
      fsmInit(&sTransactionCtx);

      bool bFlowSuccess = true;

      if (fsmProcessEvent(&sTransactionCtx, EVENT_CARD_INSERTED) != 0)
        bFlowSuccess = false;
      if (fsmGetCurrentState(&sTransactionCtx) != FSM_STATE_CARD)
        bFlowSuccess = false;

      if (fsmProcessEvent(&sTransactionCtx, EVENT_ISO_SENT) != 0)
        bFlowSuccess = false;
      if (fsmGetCurrentState(&sTransactionCtx) != FSM_STATE_WAIT_RESP)
        bFlowSuccess = false;

      if (fsmProcessEvent(&sTransactionCtx, EVENT_APPROVED) != 0)
        bFlowSuccess = false;
      if (fsmGetCurrentState(&sTransactionCtx) != FSM_STATE_IDLE)
        bFlowSuccess = false;

      if (bFlowSuccess)
      {
          printf("[PASS] Fluxo completo de transação aprovada\n");
          iPassed++;
      }
      else
      {
          printf("[FAIL] Fluxo completo de transação aprovada\n");
          iFailed++;
      }
    }

    {
      printf("\nTeste de Fluxo de Timeout:\n");
      printf("---------------------------\n");

      iTotal++;
      fsm_context_t sTimeoutCtx;
      fsmInit(&sTimeoutCtx);

      bool bTimeoutSuccess = true;
      if (fsmProcessEvent(&sTimeoutCtx, EVENT_CARD_INSERTED) != 0)
        bTimeoutSuccess = false;
      if (fsmProcessEvent(&sTimeoutCtx, EVENT_ISO_SENT) != 0)
        bTimeoutSuccess = false;
      if (fsmProcessEvent(&sTimeoutCtx, EVENT_TIMEOUT) != 0)
        bTimeoutSuccess = false;
      if (fsmGetCurrentState(&sTimeoutCtx) != FSM_STATE_IDLE)
        bTimeoutSuccess = false;

      if (bTimeoutSuccess)
      {
          printf("[PASS] Fluxo completo de timeout\n");
          iPassed++;
      }
      else
      {
          printf("[FAIL] Fluxo completo de timeout\n");
          iFailed++;
      }
    }

    {
      printf("\nTeste de Verificação de Timeout:\n");
      printf("-----------------------------------\n");

      iTotal++;
      fsm_context_t sTimeoutTestCtx;
      fsmInit(&sTimeoutTestCtx);
      fsmSetTimeout(&sTimeoutTestCtx, 1000);

      sTimeoutTestCtx.sCurrentState = FSM_STATE_WAIT_RESP;
      sTimeoutTestCtx.uiStateEntryTime = (uint32_t)time(NULL) * 1000;

      sleep(2);
      bool bTimeoutDetected = fsmCheckTimeout(&sTimeoutTestCtx);

      if (bTimeoutDetected)
      {
          printf("[PASS] Timeout detectado\n");
          iPassed++;
      }
      else
      {
          printf("[FAIL] Timeout não detectado\n");
          iFailed++;
      }
    }

    float fPassRate = (float)iPassed / iTotal * 100.0f;
    printf("\n\n=== RESUMO DOS TESTES ===\n");
    printf("Total de testes: %d\n", iTotal);
    printf("Aprovados: %d\n", iPassed);
    printf("Reprovados: %d\n", iFailed);
    printf("Porcentagem de Sucesso: %.1f%%\n", fPassRate);
    printf("========================\n");
    
    return (iFailed == 0) ? 0 : 1;
} 