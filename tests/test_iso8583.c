#include "../include/iso8583.h"

typedef struct {
    const char* pcPan;
    const char* pcAmount;
    const char* pcTerminalId;
    bool bShouldSucceed;
    const char* pcDescription;
} iso8583_test_case_t;

static const iso8583_test_case_t psIso8583Tests[] = {
    {"4539578763621486", "1000", "TERM001", true, "Transação válida - Visa"},
    {"6011000990139424", "2500", "TERM002", true, "Transação válida - Discover"},
    {"1234567812345670", "5000", "TERM003", true, "Transação válida - Teste"},
    
    {"4539578763621487", "1000", "TERM001", false, "PAN inválido - Checksum errado"},
    {"123", "1000", "TERM001", false, "PAN muito curto"},
    {"12345678901234567890", "1000", "TERM001", false, "PAN muito longo"},
    {"12345678901234a", "1000", "TERM001", false, "PAN alfanumérico"},
    {"", "1000", "TERM001", false, "PAN vazio"},
    {NULL, "1000", "TERM001", false, "PAN NULL"},
    {"1234567812345670", "0", "TERM001", false, "Valor zero"},
    {"1234567812345670", "-1000", "TERM001", false, "Valor negativo"},
    {"1234567812345670", "abc", "TERM001", false, "Valor alfanumérico"},
    {"1234567812345670", "", "TERM001", false, "Valor vazio"},
    {"1234567812345670", "1000", "", false, "Terminal vazio"},
    {"1234567812345670", "1000", NULL, false, "Terminal NULL"}
};

int main()
{
    printf("Executando Testes de ISO 8583...\n");
    printf("================================\n\n");
    
    int iTotal = 0;
    int iPassed = 0;
    int iFailed = 0;
    
    printf("Testes de Construção de Mensagens ISO 8583:\n");
    printf("--------------------------------------------\n");
    
    for (size_t idxTest = 0; idxTest < sizeof(psIso8583Tests) / sizeof(psIso8583Tests[0]); idxTest++)
    {
        const iso8583_test_case_t* psTest = &psIso8583Tests[idxTest];
        iTotal++;
        
        iso8583_message_t sMsg;
        int iResult = iso8583BuildRequest(&sMsg, psTest->pcPan, psTest->pcAmount, psTest->pcTerminalId);
        
        bool bSuccess = (iResult == 0);
        bool bExpectedSuccess = psTest->bShouldSucceed;
        
        if (bSuccess == bExpectedSuccess)
        {
            printf("[PASS] %s - %s\n", psTest->pcDescription, bSuccess ? "Construção bem-sucedida" : "Falha esperada");
            iPassed++;
        }
        else
        {
            printf("[FAIL] %s - %s\n", psTest->pcDescription, bSuccess ? "Construção inesperadamente bem-sucedida" : "Falha inesperada");
            iFailed++;
        }
    }

    {
      printf("\nTestes de Acesso a Campos:\n");
      printf("---------------------------\n");
      
      iTotal++;
      iso8583_message_t sTestMsg;
      if (iso8583BuildRequest(&sTestMsg, "4539578763621486", "1000", "TERM001") == 0)
      {
          const char* pcPan = iso8583GetField(&sTestMsg, FIELD_PAN);
          const char* pcAmount = iso8583GetField(&sTestMsg, FIELD_AMOUNT);
          const char* pcTerminal = iso8583GetField(&sTestMsg, FIELD_CARD_ACCEPTOR);
          
          if (pcPan && pcAmount && pcTerminal &&
              strcmp(pcPan, "4539578763621486") == 0 &&
              strcmp(pcAmount, "1000") == 0 &&
              strcmp(pcTerminal, "TERM001") == 0)
          {
              printf("[PASS] Acesso aos campos\n");
              iPassed++;
          }
          else
          {
              printf("[FAIL] Acesso aos campos com valores incorretos\n");
              iFailed++;
          }
      }
      else
      {
          printf("[FAIL] Não foi possível construir mensagem para teste de campos\n");
          iFailed++;
      }
    }

    {
      printf("\nTestes de Funcionalidade de Bitmap:\n");
      printf("------------------------------------\n");

      iTotal++;
      uint8_t puiBitmap[ISO_BITMAP_SIZE] = {0};

      iso8583SetBitmapField(puiBitmap, FIELD_PAN);
      iso8583SetBitmapField(puiBitmap, FIELD_AMOUNT);
      iso8583SetBitmapField(puiBitmap, FIELD_CARD_ACCEPTOR);

      bool bPanPresent = iso8583IsFieldPresent(puiBitmap, FIELD_PAN);
      bool bAmountPresent = iso8583IsFieldPresent(puiBitmap, FIELD_AMOUNT);
      bool bTerminalPresent = iso8583IsFieldPresent(puiBitmap, FIELD_CARD_ACCEPTOR);
      bool bNonExistentField = iso8583IsFieldPresent(puiBitmap, 99);

      if (bPanPresent && bAmountPresent && bTerminalPresent && !bNonExistentField)
      {
          printf("[PASS] Funcionalidade de bitmap\n");
          iPassed++;
      }
      else
      {
          printf("[FAIL] Funcionalidade de bitmap com problemas\n");
          iFailed++;
      }
    }

    {
      printf("\nTestes de Serialização e Parsing:\n");
      printf("----------------------------------\n");
      
      iTotal++;
      iso8583_message_t sOriginalMsg, sParsedMsg;
      uint8_t puiBuffer[ISO_MAX_MESSAGE_SIZE];
      
      if (iso8583BuildRequest(&sOriginalMsg, "4539578763621486", "1000", "TERM001") == 0)
      {
          int iSerializedLen = iso8583SerializeMessage(&sOriginalMsg, puiBuffer, sizeof(puiBuffer));
          if (iSerializedLen > 0)
          {
              int iParsedLen = iso8583ParseMessage(puiBuffer, iSerializedLen, &sParsedMsg);
              if (iParsedLen > 0)
              {
                  // Compare key fields
                  const char* pcOriginalPan = iso8583GetField(&sOriginalMsg, FIELD_PAN);
                  const char* pcParsedPan = iso8583GetField(&sParsedMsg, FIELD_PAN);
                  
                  if (pcOriginalPan && pcParsedPan && strcmp(pcOriginalPan, pcParsedPan) == 0)
                  {
                      printf("[PASS] Serialização e parsing funcionando corretamente\n");
                      iPassed++;
                  }
                  else
                  {
                      printf("[FAIL] Serialização e parsing com dados incorretos\n");
                      iFailed++;
                  }
              }
              else
              {
                  printf("[FAIL] Falha no parsing da mensagem\n");
                  iFailed++;
              }
          }
          else
          {
              printf("[FAIL] Falha na serialização da mensagem\n");
              iFailed++;
          }
      }
      else
      {
          printf("[FAIL] Não foi possível construir mensagem para teste de serialização\n");
          iFailed++;
      }
    }

    {
      printf("\nTestes de Construção de Resposta:\n");
      printf("----------------------------------\n");

      iTotal++;
      iso8583_message_t sRequest, sResponse;
      if (iso8583BuildRequest(&sRequest, "4539578763621486", "1000", "TERM001") == 0)
      {
          if (iso8583BuildResponse(&sResponse, &sRequest, RC_SUCCESS) == 0)
          {
              const char* pcResponseCode = iso8583GetField(&sResponse, FIELD_RESPONSE_CODE);
              if (pcResponseCode && strcmp(pcResponseCode, RC_SUCCESS) == 0)
              {
                  printf("[PASS] Construção de resposta\n");
                  iPassed++;
              }
              else
              {
                  printf("[FAIL] Código de resposta incorreto\n");
                  iFailed++;
              }
          }
          else
          {
              printf("[FAIL] Falha na construção da resposta\n");
              iFailed++;
          }
      }
      else
      {
          printf("[FAIL] Não foi possível construir requisição para teste de resposta\n");
          iFailed++;
      }
    }

    {
      printf("\nTestes de Parâmetro NULL:\n");
      printf("--------------------------\n");
      
      iTotal++;
      iso8583_message_t sNullMsg;
      int iNullResult = iso8583BuildRequest(&sNullMsg, NULL, "1000", "TERM001");
      if (iNullResult != 0)
      {
          printf("[PASS] Tratamento de parâmetros NULL\n");
          iPassed++;
      }
      else
      {
          printf("[FAIL] Aceitou parâmetros NULL\n");
          iFailed++;
      }
    }

    {
      printf("\nTestes de Campo com Valor NULL:\n");
      printf("--------------------------\n");
      iTotal++;
      iso8583_message_t sFieldMsg;
      iso8583InitMessage(&sFieldMsg);
      int iFieldResult = iso8583SetField(&sFieldMsg, FIELD_PAN, NULL);
      if (iFieldResult != 0)
      {
          printf("[PASS] Tratamento de campo com valor NULL\n");
          iPassed++;
      }
      else
      {
          printf("[FAIL] Aceitou campo NULL\n");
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