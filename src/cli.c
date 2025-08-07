#include "../include/cli.h"
#include "../include/iso8583.h"
#include "../include/fsm.h"
#include "../include/logging.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

static const char* pcDemoTerminals[] = {
    "TERM001",
    "TERM002",
    "TERM003"
};

static const char* simulateNetworkResponse(const char* pcAmount)
{
    int iAmount = atoi(pcAmount);
    if (iAmount < 5000)
        return RC_SUCCESS;
    else
        return RC_INSUFFICIENT_FUND;
}

void cliRunDemo()
{
    printf("\n\n=== MODO DEMO DO SIMULADOR POS ===\n");
    printf("Digite os dados da transação:\n\n");

    fsm_context_t sFsmCtx;
    fsmInit(&sFsmCtx);
    loggingInit();
    
    printf("Simulando inserção de cartão...\n");
    fsmProcessEvent(&sFsmCtx, EVENT_CARD_INSERTED);
    
    char pcPan[20];
    printf("Digite o número do cartão (PAN): ");
    if (fgets(pcPan, sizeof(pcPan), stdin) != NULL) {
        pcPan[strcspn(pcPan, "\n")] = 0;
    }
    
    if (!validateLuhn(pcPan)) {
        printf("ERRO: Número do cartão inválido!\n");
        return;
    }
    
    char pcAmount[16];
    printf("Digite o valor da transação (em centavos, ex: 1000 = R$10,00): ");
    if (fgets(pcAmount, sizeof(pcAmount), stdin) != NULL) {
        pcAmount[strcspn(pcAmount, "\n")] = 0;
    }
    
    int iAmount = atoi(pcAmount);
    if (iAmount <= 0) {
        printf("ERRO: Valor inválido!\n");
        return;
    }
    
    int idxTerminal = rand() % (sizeof(pcDemoTerminals) / sizeof(pcDemoTerminals[0]));
    const char* pcTerminalId = pcDemoTerminals[idxTerminal];
    
    printf("\nDados da transação:\n");
    printf("Número do Cartão: %s\n", pcPan);
    printf("Valor: R$%s,%02s\n", pcAmount, pcAmount + strlen(pcAmount) - 2);
    printf("ID do Terminal: %s\n\n", pcTerminalId);

    iso8583_message_t sRequest, sResponse;
    if (iso8583BuildRequest(&sRequest, pcPan, pcAmount, pcTerminalId) != 0)
    {
        printf("ERRO: Falha ao construir requisição ISO 8583\n");
        return;
    }

    printf("Construindo mensagem de requisição ISO 8583...\n");
    iso8583PrintMessage(&sRequest);

    // Simulate sending message
    fsmProcessEvent(&sFsmCtx, EVENT_ISO_SENT);

    printf("Enviando para a rede...\n");
    // Simulate network response
    const char* pcResponseCode = simulateNetworkResponse(pcAmount);
    printf("Código de resposta: %s\n", pcResponseCode);

    if (iso8583BuildResponse(&sResponse, &sRequest, pcResponseCode) != 0)
    {
        printf("ERRO: Falha ao construir resposta ISO 8583\n");
        return;
    }

    iso8583PrintMessage(&sResponse);

    // Process response
    FSM_STATE sFinalState;
    if (strcmp(pcResponseCode, RC_SUCCESS) == 0)
    {
        fsmProcessEvent(&sFsmCtx, EVENT_APPROVED);
        sFinalState = FSM_STATE_APPROVED;
    }
    else
    {
        fsmProcessEvent(&sFsmCtx, EVENT_DECLINED);
        sFinalState = FSM_STATE_DECLINED;
    }
    
    loggingAddTransaction(&sRequest, &sResponse, sFinalState);
    
    printf("\nTransação de demonstração concluída.\n");
    printf("================================\n");
}

void cliRunTests()
{
    printf("\n\n=== MODO TESTE DO SIMULADOR POS ===\n");
    printf("Executando testes automatizados...\n\n");
    
    printf("1. Executando testes do algoritmo de Luhn...\n");
    system("make test_luhn");
    printf("\n");
    
    printf("2. Executando testes de mascaramento de PAN...\n");
    system("make test_pan_masking");
    printf("\n");
    
    printf("3. Executando testes de transições de estado da FSM...\n");
    system("make test_fsm");
    printf("\n");
    
    printf("4. Executando testes de ISO 8583...\n");
    system("make test_iso8583");
    printf("\n");
    
    printf("5. Executando testes de memória flash e logging...\n");
    system("make test_flash");
    printf("\n");
    
    printf("=== TODOS OS TESTES CONCLUÍDOS ===\n");
    printf("Verifique os resultados individuais acima.\n");
    printf("=====================================\n");
}

void cliHelp()
{
    printf("\nCLI do Simulador POS - Comandos Disponíveis:\n");
    printf("\tdemo  - Executar transação de demonstração\n");
    printf("\ttest  - Executar testes automatizados\n");
    printf("\tlogs  - Visualizar logs de transações\n");
    printf("\tclear - Limpar todos os logs de transações\n");
    printf("\thelp  - Mostrar esta mensagem de ajuda\n");
    printf("\texit  - Sair do simulador\n\n");
}

void cliRunInteractive()
{
    printf("=== SIMULADOR POS ===\n");
    printf("Digite 'help' para ver os comandos disponíveis.\n\n");
    
    char pcCommand[256];
    
    while (1)
    {
        printf("pos> ");
        if (fgets(pcCommand, sizeof(pcCommand), stdin) == NULL)
            break;

        if (strlen(pcCommand) == 0)
            continue;

        pcCommand[strcspn(pcCommand, "\n")] = '\0';
        
        if (strcmp(pcCommand, "demo") == 0)
            cliRunDemo();
        else if (strcmp(pcCommand, "test") == 0)
            cliRunTests();
        else if (strcmp(pcCommand, "logs") == 0)
            loggingListTransactions();
        else if (strcmp(pcCommand, "clear") == 0)
            loggingClearLogs();
        else if (strcmp(pcCommand, "help") == 0)
            cliHelp();
        else if (strcmp(pcCommand, "exit") == 0)
        {
            printf("Saindo do Simulador POS...\n");
            break;
        }
        else
        {
            printf("Comando desconhecido: %s\n", pcCommand);
            printf("Digite 'help' para ver os comandos disponíveis.\n");
        }
    }
}
