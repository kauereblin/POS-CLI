#ifndef LOGGING_H
#define LOGGING_H

#include "base.h"
#include "iso8583.h"

typedef struct {
    uint32_t uiTimestamp;
    FSM_STATE sState;
    char pcPan[20];
    char pcAmount[16];
    char pcTerminalId[16];
    char pcResponseCode[4];
    bool bApproved;
} log_entry_t;

uint32_t loggingGetTimestamp();

void flashLogEncrypt(uint8_t *puiData, size_t len);
void flashLogDecrypt(uint8_t *puiData, size_t len);

void loggingInit();
int loggingAddTransaction(const iso8583_message_t *request, const iso8583_message_t *response, FSM_STATE final_state);
int loggingListTransactions();
int loggingClearLogs();

void flashLogWrite(const log_entry_t *psEntry);
int flashLogRead(log_entry_t *psEntries, int iMaxEntries);


void loggingPrintEntry(const log_entry_t *psEntry);

#endif // LOGGING_H 