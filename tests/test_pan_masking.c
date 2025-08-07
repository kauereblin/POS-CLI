#include "../include/base.h"

typedef struct {
    const char* pcInputPan;
    const char* pcExpectedMasked;
    const char* pcDescription;
} pan_masking_test_case_t;

static const pan_masking_test_case_t psMaskingTests[] = {
    {"4539578763621486", "453957******1486", "Cartão Visa padrão 16 dígitos"},
    {"6011000990139424", "601100******9424", "Cartão Discover padrão 16 dígitos"},
    {"1234567890123456", "123456******3456", "Cartão de teste padrão 16 dígitos"},
    {"5425233430109903", "542523******9903", "Cartão Mastercard padrão 16 dígitos"},

    {"79927398713", "799273*8713", "Cartão de 11 dígitos"},
    {"123456789012345", "123456*****2345", "Cartão de 15 dígitos"},
    {"12345678901234567", "123456*******4567", "Cartão de 17 dígitos"},
    {"123456789012345678", "123456********5678", "Cartão de 18 dígitos"},
    {"1234567890123456789", "123456*********6789", "Cartão de 19 dígitos"},

    {"123456", "123456", "Muito curto para mascarar (6 dígitos)"},
    {"1234567", "1234567", "Muito curto para mascarar (7 dígitos)"},
    {"12345678", "12345678", "Muito curto para mascarar (8 dígitos)"},
    {"123456789", "123456789", "Muito curto para mascarar (9 dígitos)"},
    {"1234567890", "1234567890", "Muito curto para mascarar (10 dígitos)"},

    {"0000000000000000", "000000******0000", "Todos zeros"},
    {"1111111111111111", "111111******1111", "Todos uns"},
    {"9999999999999999", "999999******9999", "Todos noves"},

    {"1234567890123456", "123456******3456", "Padrão misto"},
    {"9876543210987654", "987654******7654", "Padrão reverso"},
    {"1111222233334444", "111122******4444", "Padrão repetitivo"}
};

int main()
{
    printf("Executando Testes de Mascaramento de PAN...\n");
    printf("==========================================\n\n");
    
    int iTotal = 0;
    int iPassed = 0;
    int iFailed = 0;
    
    printf("Testes de Mascaramento de PAN:\n");
    printf("-------------------------------\n");
    
    for (size_t idxTest = 0; idxTest < sizeof(psMaskingTests) / sizeof(psMaskingTests[0]); idxTest++)
    {
        const pan_masking_test_case_t* psTest = &psMaskingTests[idxTest];
        iTotal++;
        
        char pcMaskedPan[64];
        maskPan(psTest->pcInputPan, pcMaskedPan);
        
        if (strcmp(pcMaskedPan, psTest->pcExpectedMasked) == 0)
        {
            printf("[PASS] PAN: %s -> %s - %s\n", psTest->pcInputPan, pcMaskedPan, psTest->pcDescription);
            iPassed++;
        }
        else
        {
            printf("[FAIL] PAN: %s -> %s (esperado %s) - %s\n", psTest->pcInputPan, pcMaskedPan, psTest->pcExpectedMasked, psTest->pcDescription);
            iFailed++;
        }
    }

    char pcMaskedPan[64];
    {
      iTotal++;
      maskPan(NULL, pcMaskedPan);
      if (strcmp(pcMaskedPan, "INVALID") == 0)
      {
          printf("[PASS] Entrada NULL\n");
          iPassed++;
      }
      else
      {
          printf("[FAIL] Entrada NULL (obtido: %s)\n", pcMaskedPan);
          iFailed++;
      }
    }

    {
      iTotal++;
      maskPan("", pcMaskedPan);
      if (strcmp(pcMaskedPan, "") == 0)
      {
          printf("[PASS] String vazia\n");
          iPassed++;
      }
      else
      {
          printf("[FAIL] String vazia (obtido: %s)\n", pcMaskedPan);
          iFailed++;
      }
    }

    {
      iTotal++;
      maskPan("1", pcMaskedPan);
      if (strcmp(pcMaskedPan, "1") == 0)
      {
          printf("[PASS] Caractere único\n");
          iPassed++;
      }
      else
      {
          printf("[FAIL] Caractere único (obtido: %s)\n", pcMaskedPan);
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