#include "include/base.h"
#include "include/iso8583.h"
#include "include/fsm.h"
#include "include/logging.h"
#include "include/cli.h"

void PrintMenu(const char* pcProgramName)
{
    printf("Uso: %s [modo]\n", pcProgramName);
    printf("Modos:\n");
    printf("\tinteractive  - Executar CLI interativo (padrão)\n");
    printf("\tdemo         - Executar transação de demonstração única\n");
    printf("\ttest         - Executar testes automatizados\n");
    printf("\thelp         - Mostrar esta mensagem de ajuda\n");
    printf("\nExemplos:\n");
    printf("\t%s              # Modo interativo\n", pcProgramName);
    printf("\t%s demo         # Modo demo\n", pcProgramName);
    printf("\t%s test         # Modo teste\n", pcProgramName);
}

int main(int argc, char* argv[])
{
    srand((unsigned int)time(NULL));

    const char* pcMode = "interactive";
    if (argc > 1)
        pcMode = argv[1];

    flashInit();
    loggingInit();
    
    if (strcmp(pcMode, "demo") == 0)
    {
        printf("\nExecutando em modo DEMO...\n\n");
        cliRunDemo();
    }
    else if (strcmp(pcMode, "test") == 0)
    {
        printf("\nExecutando em modo TESTE...\n\n");
        cliRunTests();
    }
    else if (strcmp(pcMode, "help") == 0 || strcmp(pcMode, "-h") == 0 || strcmp(pcMode, "--help") == 0)
    {
        PrintMenu(argv[0]);
    }
    else if (strcmp(pcMode, "interactive") == 0)
    {
        printf("\nExecutando em modo INTERATIVO...\n\n");
        cliRunInteractive();
    }
    else
    {
        printf("\nModo desconhecido: %s\n", pcMode);
        PrintMenu(argv[0]);
        return 1;
    }
    
    return 0;
}
