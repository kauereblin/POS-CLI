#include "../include/logging.h"
#include <fsm.h>

#define LOG_ENTRY_SIZE sizeof(log_entry_t)
#define MAX_LOG_ENTRIES (FLASH_SIZE / LOG_ENTRY_SIZE)
#define LOG_HEADER_SIZE 4

typedef struct {
    uint16_t idLogArea;
    uint16_t uiEntryCount;
} log_header_t;

#define LOG_MAGIC 0x1234

uint32_t loggingGetTimestamp()
{
    return (uint32_t)time(NULL);
}

void flashLogEncrypt(uint8_t *puiData, size_t len)
{
    if (!puiData)
        return;
    
    for (size_t idx = 0; idx < len; idx++)
        puiData[idx] ^= XOR_KEY;
}

void flashLogDecrypt(uint8_t *puiData, size_t len)
{
    if (!puiData)
        return;
    
    for (size_t idx = 0; idx < len; idx++)
        puiData[idx] ^= XOR_KEY;
}

void loggingInit()
{
    flashInit();

    log_header_t sHeader;
    flashRead(0, (uint8_t*)&sHeader, sizeof(sHeader));
    flashLogDecrypt((uint8_t*)&sHeader, sizeof(sHeader));
    
    if (sHeader.idLogArea != LOG_MAGIC)
    {
        sHeader.idLogArea = LOG_MAGIC;
        sHeader.uiEntryCount = 0;

        flashLogEncrypt((uint8_t*)&sHeader, sizeof(sHeader));
        flashWrite(0, (uint8_t*)&sHeader, sizeof(sHeader));
    }
}

void flashLogWrite(const log_entry_t *psEntry)
{
    if (!psEntry)
        return;

    // Current header
    log_header_t sHeader;
    flashRead(0, (uint8_t*)&sHeader, sizeof(sHeader));
    flashLogDecrypt((uint8_t*)&sHeader, sizeof(sHeader));
    
    if (sHeader.idLogArea != LOG_MAGIC)
    {
        sHeader.idLogArea = LOG_MAGIC;
        sHeader.uiEntryCount = 0;
    }
    
    // Circular buffer: overwrite oldest entry
    if (sHeader.uiEntryCount >= MAX_LOG_ENTRIES)
        sHeader.uiEntryCount = 0;

    // New entry address
    uint16_t uiEntryAddr = LOG_HEADER_SIZE + (sHeader.uiEntryCount * LOG_ENTRY_SIZE);

    log_entry_t sEncryptedEntry = *psEntry;
    flashLogEncrypt((uint8_t*)&sEncryptedEntry, sizeof(sEncryptedEntry));
    flashWrite(uiEntryAddr, (uint8_t*)&sEncryptedEntry, sizeof(sEncryptedEntry));

    sHeader.uiEntryCount++;
    flashLogEncrypt((uint8_t*)&sHeader, sizeof(sHeader));
    flashWrite(0, (uint8_t*)&sHeader, sizeof(sHeader));
}

int flashLogRead(log_entry_t *psEntries, int iMaxEntries)
{
    if (!psEntries || iMaxEntries <= 0)
        return 0;
    
    log_header_t sHeader;
    flashRead(0, (uint8_t*)&sHeader, sizeof(sHeader));
    flashLogDecrypt((uint8_t*)&sHeader, sizeof(sHeader));
    
    if (sHeader.idLogArea != LOG_MAGIC)
        return 0;
    
    int iEntriesToRead = (sHeader.uiEntryCount < iMaxEntries) ? sHeader.uiEntryCount : iMaxEntries;
    
    for (int i = 0; i < iEntriesToRead; i++)
    {
        uint16_t uiEntryAddr = LOG_HEADER_SIZE + (i * LOG_ENTRY_SIZE);
        flashRead(uiEntryAddr, (uint8_t*)&psEntries[i], sizeof(log_entry_t));
        flashLogDecrypt((uint8_t*)&psEntries[i], sizeof(log_entry_t));
    }
    
    return iEntriesToRead;
}

int loggingAddTransaction(const iso8583_message_t *request, const iso8583_message_t *response, FSM_STATE final_state)
{
    if (!request) return -1;

    log_entry_t sEntry;
    sEntry.uiTimestamp = loggingGetTimestamp();
    sEntry.sState = final_state;

    const char *pcPan = iso8583GetField(request, FIELD_PAN);
    if (pcPan)
        maskPan(pcPan, sEntry.pcPan);
    else
        strcpy(sEntry.pcPan, "UNKNOWN");
    
    const char *pcAmount = iso8583GetField(request, FIELD_AMOUNT);
    if (pcAmount)
    {
        strncpy(sEntry.pcAmount, pcAmount, sizeof(sEntry.pcAmount) - 1);
        sEntry.pcAmount[sizeof(sEntry.pcAmount) - 1] = '\0';
    }
    else
        strcpy(sEntry.pcAmount, "0");
    
    const char *pcTerminalId = iso8583GetField(request, FIELD_CARD_ACCEPTOR);
    if (pcTerminalId)
    {
        strncpy(sEntry.pcTerminalId, pcTerminalId, sizeof(sEntry.pcTerminalId) - 1);
        sEntry.pcTerminalId[sizeof(sEntry.pcTerminalId) - 1] = '\0';
    }
    else
        strcpy(sEntry.pcTerminalId, "UNKNOWN");
    
    if (response)
    {
        const char *pcResponseCode = iso8583GetField(response, FIELD_RESPONSE_CODE);
        if (pcResponseCode)
        {
            strncpy(sEntry.pcResponseCode, pcResponseCode, sizeof(sEntry.pcResponseCode) - 1);
            sEntry.pcResponseCode[sizeof(sEntry.pcResponseCode) - 1] = '\0';
        }
        else
            strcpy(sEntry.pcResponseCode, RC_SUCCESS);
    }
    else
        strcpy(sEntry.pcResponseCode, "TO");
    
    sEntry.bApproved = (final_state == FSM_STATE_APPROVED);
    flashLogWrite(&sEntry);
    
    printf("LOG: Transação registrada (PAN: %s, Valor: %s, Status: %s)\n",
           sEntry.pcPan, sEntry.pcAmount, sEntry.bApproved ? "APROVADA" : "REJEITADA");

    return 0;
}

int loggingListTransactions()
{
    log_entry_t psEntries[MAX_LOG_ENTRIES];
    int iCount = flashLogRead(psEntries, MAX_LOG_ENTRIES);
    
    if (iCount == 0)
    {
        printf("Nenhum log de transação encontrado.\n");
        return 0;
    }
    
    printf("\n=== LOGS DE TRANSAÇÕES ===\n");
    printf("Total de entradas: %d\n\n", iCount);
    
    for (int idx = 0; idx < iCount; idx++)
    {
        printf("Entrada %d:\n", idx + 1);
        loggingPrintEntry(&psEntries[idx]);
        printf("\n");
    }
    
    printf("========================\n");
    return iCount;
}

int loggingClearLogs()
{
    flashErase();
    loggingInit();
    printf("LOG: Todos os logs de transações foram limpos.\n");
    return 0;
}

void loggingPrintEntry(const log_entry_t* psEntry)
{
    if (!psEntry)
        return;

    time_t uiTimestamp = (time_t)psEntry->uiTimestamp;
    struct tm *ptmInfo = localtime(&uiTimestamp);
    char pcTimeStr[26];
    strftime(pcTimeStr, sizeof(pcTimeStr), "%Y-%m-%d %H:%M:%S", ptmInfo);

    printf("\tTimestamp: %s\n", pcTimeStr);
    printf("\tEstado: %s\n", fsmStateToString(psEntry->sState));
    printf("\tPAN: %s\n", psEntry->pcPan);
    printf("\tValor: %s\n", psEntry->pcAmount);
    printf("\tID do Terminal: %s\n", psEntry->pcTerminalId);
    printf("\tCódigo de Resposta: %s\n", psEntry->pcResponseCode);
    printf("\tStatus: %s\n", psEntry->bApproved ? "APROVADA" : "REJEITADA");
} 