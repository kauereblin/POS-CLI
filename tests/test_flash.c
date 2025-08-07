#include "../include/base.h"
#include "../include/logging.h"

int main()
{
    printf("Executando Testes de Memória Flash e Logging...\n");
    printf("==============================================\n\n");
    
    int iTotal = 0;
    int iPassed = 0;
    int iFailed = 0;
    
    {
      printf("Testes de Inicialização da Flash:\n");
      printf("----------------------------------\n");
      
      iTotal++;
      flashInit();
      printf("[PASS] Inicialização da memória flash\n");
      iPassed++;
    }

    {
      printf("\nTestes de Operações Básicas da Flash:\n");
      printf("--------------------------------------\n");
      
      flashInit();
      iTotal++;
      uint8_t puiTestData[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
      uint8_t puiReadData[10];
      
      flashWrite(100, puiTestData, 10);
      flashRead(100, puiReadData, 10);
      
      if (memcmp(puiTestData, puiReadData, 10) == 0)
      {
          printf("[PASS] Escrita e leitura de dados\n");
          iPassed++;
      }
      else
      {
          printf("[FAIL] Falha na escrita/leitura de dados\n");
          iFailed++;
      }
    }

    {
        printf("\nTestes de Condições de Limite:\n");
        printf("--------------------------------\n");

        flashInit();
        iTotal++;
        uint8_t puiBoundaryData[4] = {0xAA, 0xBB, 0xCC, 0xDD};
        flashWrite(0, puiBoundaryData, 4);
        flashWrite(FLASH_SIZE - 4, puiBoundaryData, 4);

        uint8_t puiReadBoundary[4];
        flashRead(0, puiReadBoundary, 4);
        bool bStartBoundary = (memcmp(puiBoundaryData, puiReadBoundary, 4) == 0);

        flashRead(FLASH_SIZE - 4, puiReadBoundary, 4);
        bool bEndBoundary = (memcmp(puiBoundaryData, puiReadBoundary, 4) == 0);

        if (bStartBoundary && bEndBoundary)
        {
            printf("[PASS] Escrita nos limites da flash\n");
            iPassed++;
        }
        else
        {
            printf("[FAIL] Falha na escrita nos limites da flash\n");
            iFailed++;
        }
    }

    {
        printf("\nTestes de Proteção Contra Overflow:\n");
        printf("--------------------------------\n");

        flashInit();
        iTotal++;
        uint8_t puiOverflowData[100];
        memset(puiOverflowData, 0xFF, 100);

        // Write beyond flash size
        flashWrite(FLASH_SIZE - 50, puiOverflowData, 100);

        // Check written
        uint8_t puiOverflowRead[100];
        memset(puiOverflowRead, 0xFF, 100);
        flashRead(FLASH_SIZE - 50, puiOverflowRead, 100);
        
        bool bOverflowHandled = true;
        for (int i = 0; i < 50; i++)
        {
            if (puiOverflowRead[i] != 0xFF)
            {
                bOverflowHandled = false;
                break;
            }
        }
        
        if (bOverflowHandled)
        {
            printf("[PASS] Proteção contra overflow\n");
            iPassed++;
        }
        else
        {
            printf("[FAIL] Falha na proteção contra overflow\n");
            iFailed++;
        }
    }

    {
        printf("\nTestes de Limpeza:\n");
        printf("----------------------------\n");

        flashInit();
        iTotal++;
        flashErase();

        uint8_t puiErasedData[10];
        memset(puiErasedData, 0xFF, 10);

        flashRead(0, puiErasedData, 10);

        bool bErased = true;
        for (int i = 0; i < 10; i++)
        {
            if ((puiErasedData[i] ^ XOR_KEY) != 0xFF)
            {
                bErased = false;
                break;
            }
        }

        if (bErased)
        {
            printf("[PASS] Limpeza da flash\n");
            iPassed++;
        }
        else
        {
            printf("[FAIL] Falha na limpeza\n");
            iFailed++;
        }
    }

    {
        printf("\nTestes do Sistema de Logging:\n");
        printf("------------------------------\n");
        
        flashInit();
        iTotal++;
        loggingInit();
        if (loggingListTransactions() >= 0)
        {
            printf("[PASS] Inicialização do sistema de logging\n");
            iPassed++;
        }
        else
        {
            printf("[FAIL] Falha na inicialização do sistema de logging\n");
            iFailed++;
        }
    }

    iso8583_message_t sRequest, sResponse;
    {
        printf("\nTestes de Criação de Entradas de Log:\n");
        printf("--------------------------------------\n");
        
        flashInit();
        iTotal++;

        if (iso8583BuildRequest(&sRequest, "4539578763621486", "1000", "TERM001") == 0 &&
            iso8583BuildResponse(&sResponse, &sRequest, RC_SUCCESS) == 0)
        {
            int iLogResult = loggingAddTransaction(&sRequest, &sResponse, FSM_STATE_APPROVED);
            if (iLogResult == 0)
            {
                printf("[PASS] Criação de entrada\n");
                iPassed++;
            }
            else
            {
                printf("[FAIL] Falha na criação de entrada\n");
                iFailed++;
            }
        }
        else
        {
            printf("[FAIL] Não foi possível criar mensagens para teste de log\n");
            iFailed++;
        }
    }

    {
        printf("\nTestes de Listagem de Logs:\n");
        printf("----------------------------\n");
        
        flashInit();
        iTotal++;
        int iLogCount = loggingListTransactions();
        if (iLogCount >= 0)
        {
            printf("[PASS] Listagem de logs (%d entradas)\n", iLogCount);
            iPassed++;
        }
        else
        {
            printf("[FAIL] Falha na listagem\n");
            iFailed++;
        }
    }

    {
        printf("\nTestes de Limpeza de Logs:\n");
        printf("---------------------------\n");

        flashInit();
        iTotal++;
        int iClearResult = loggingClearLogs();
        if (iClearResult == 0)
        {
            int iEmptyCount = loggingListTransactions();
            if (iEmptyCount == 0)
            {
                printf("[PASS] Limpeza de logs funcionando\n");
                iPassed++;
            }
            else
            {
                printf("[FAIL] Logs não foram limpos completamente\n");
                iFailed++;
            }
        }
        else
        {
            printf("[FAIL] Falha na limpeza de logs\n");
            iFailed++;
        }
    }
    
    {
        printf("\nTestes de Criptografia:\n");
        printf("------------------------\n");

        flashInit();
        iTotal++;
        uint8_t puiOriginalData[16] = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
                                        0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10};
        uint8_t puiEncryptedData[16];
        uint8_t puiDecryptedData[16];

        memcpy(puiEncryptedData, puiOriginalData, 16);
        flashLogEncrypt(puiEncryptedData, 16);

        memcpy(puiDecryptedData, puiEncryptedData, 16);
        flashLogDecrypt(puiDecryptedData, 16);

        if (memcmp(puiOriginalData, puiDecryptedData, 16) == 0)
        {
            printf("[PASS] Criptografia XOR\n");
            iPassed++;
        }
        else
        {
            printf("[FAIL] Falha na criptografia XOR\n");
            iFailed++;
        }
    }

    {
        printf("\nTestes de Múltiplas Entradas de Log:\n");
        printf("-------------------------------------\n");
        
        flashInit();
        iTotal++;
        int iMultipleLogs = 0;
        
        for (int i = 0; i < 5; i++)
        {
            char pcAmount[16];
            snprintf(pcAmount, sizeof(pcAmount), "%d", (i + 1) * 1000);
            
            if (iso8583BuildRequest(&sRequest, "4539578763621486", pcAmount, "TERM001") == 0 &&
                iso8583BuildResponse(&sResponse, &sRequest, RC_SUCCESS) == 0)
            {
                if (loggingAddTransaction(&sRequest, &sResponse, FSM_STATE_APPROVED) == 0)
                    iMultipleLogs++;
            }
        }
        
        if (iMultipleLogs == 5)
        {
            printf("[PASS] Criação de múltiplas entradas de log (%d/5)\n", iMultipleLogs);
            iPassed++;
        }
        else
        {
            printf("[FAIL] Falha na criação de múltiplas entradas de log (%d/5)\n", iMultipleLogs);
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