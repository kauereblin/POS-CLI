#include "../include/base.h"

typedef struct {
    const char* pcPan;
    bool bExpected;
    const char* pcDescription;
} luhn_test_case_t;

static const luhn_test_case_t psTestCases[] = {
    {"4539578763621486", true, "Cartão Visa válido"},
    {"6011000990139424", true, "Cartão Discover válido"},
    {"1234567812345670", true, "Cartão teste válido"},
    {"4532015112830366", true, "Cartão Visa válido"},
    {"5425233430109903", true, "Cartão Mastercard válido"},
    
    {"4539578763621487", false, "Cartão Visa Inválido (último dígito)"},
    {"6011000990139425", false, "Cartão Discover Inválido (último dígito)"},
    {"1234567812345678", false, "Cartão teste Inválido "},
    {"79927398714", false, "Cartão teste Inválido (último dígito)"},
    
    {"", false, "Vazio"},
    {"123", false, "Muito curto (3 dígitos)"},
    {"12345678901234567890", false, "Muito longo (20 dígitos)"},
    {"1234567890123456789", false, "Muito longo (19 dígitos)"},
    {"123456789012", false, "Muito curto (12 dígitos)"},
    {"1234567890123", false, "Comprimento válido mas checksum inválido"},
    
    {"12345678901234a", false, "Alfanumérico"},
    {"12345678901234A", false, "Alfanumérico (maiúsculo)"},
    {"12345678901234 ", false, "Alfanumérico (espaço)"},
    {"12345678901234-", false, "Alfanumérico (hífen)"},
    
    {"0000000000000000", true, "Tudo zero (válido)"},
    {"1111111111111111", false, "Tudo uns (inválido)"},
    {"2222222222222222", false, "Tudo dois (inválido)"},
    {"3333333333333333", false, "Tudo três (inválido)"},
    {"4444444444444444", false, "Tudo quatros (inválido)"},
    {"5555555555555555", false, "Tudo cincos (inválido)"},
    {"6666666666666666", false, "Tudo seis (inválido)"},
    {"7777777777777777", false, "Tudo setes (inválido)"},
    {"8888888888888888", true, "Tudo oitos (válido)"},
    {"9999999999999999", false, "Tudo noves (inválido)"}
};

int main()
{
    printf("Executando Testes de Algoritmo de Luhn...\n");
    printf("================================\n\n");

    int iTotal = 0;
    int iPassed = 0;
    int iFailed = 0;

    printf("\nTestes Algoritmo de Luhn:\n");
    printf("--------------------------------\n");
    for (size_t idxTest = 0; idxTest < sizeof(psTestCases) / sizeof(psTestCases[0]); idxTest++)
    {
        const luhn_test_case_t* psTest = &psTestCases[idxTest];
        iTotal++;
        
        bool bResult = validateLuhn(psTest->pcPan);
        if (bResult == psTest->bExpected)
        {
            printf("[PASS] PAN: %s - %s\n", psTest->pcPan, psTest->pcDescription);
            iPassed++;
        }
        else
        {
            printf("[FAIL] PAN: %s - %s (esperado %s obtido %s)\n", 
                   psTest->pcPan, psTest->pcDescription,
                   psTest->bExpected ? "válido" : "inválido",
                   bResult ? "válido" : "inválido");
            iFailed++;
        }
    }
    
    {
        printf("\nTestes de Parâmetro NULL:\n");
        printf("----------------------\n");
        
        iTotal++;
        char pcMaskedPan[64];
        maskPan(NULL, pcMaskedPan);
        if (strcmp(pcMaskedPan, "INVALID") == 0)
        {
            printf("[PASS] Tratamento de parâmetros NULL\n");
            iPassed++;
        }
        else
        {
            printf("[FAIL] Tratamento de parâmetros NULL (mascarado: %s)\n", pcMaskedPan);
            iFailed++;
        }
    }

    float fPassRate = (float)iPassed / iTotal * 100.0f;
    printf("\n\n=== RESUMO DOS TESTES ===\n");
    printf("Total tests: %d\n", iTotal);
    printf("Passed: %d\n", iPassed);
    printf("Failed: %d\n", iFailed);
    printf("Porcentagem de Sucesso: %.1f%%\n", fPassRate);
    printf("===================\n");
    
    return (iFailed == 0) ? 0 : 1;
} 