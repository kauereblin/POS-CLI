#ifndef BASE_H
#define BASE_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <time.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define ISO_MAX_MESSAGE_SIZE 512
#define ISO_MAX_FIELDS 128
#define ISO_BITMAP_SIZE 8

typedef enum {
    FSM_STATE_IDLE,
    FSM_STATE_CARD,
    FSM_STATE_ISO_SEND,
    FSM_STATE_WAIT_RESP,
    FSM_STATE_APPROVED,
    FSM_STATE_DECLINED,
    FSM_STATE_TIMEOUT
} FSM_STATE;

typedef enum {
    EVENT_CARD_INSERTED,
    EVENT_ISO_SENT,
    EVENT_APPROVED,
    EVENT_DECLINED,
    EVENT_TIMEOUT,
    EVENT_RESET
} FSM_EVENT;

// ISO 8583 Message Types Indicator
#define MTI_REQUEST  0x0200
#define MTI_RESPONSE 0x0210

// Required Fields
#define FIELD_PAN          2   // Primary Account Number
#define FIELD_PROC_CODE    3   // Processing Code
#define FIELD_AMOUNT       4   // Transaction Amount
#define FIELD_TRANSMISSION 7   // Transmission Date & Time
#define FIELD_STAN         11  // Systems Trace Audit Number
#define FIELD_TIME         12  // Local Transaction Time
#define FIELD_RRN          37  // Retrieval Reference Number
#define FIELD_RESPONSE_CODE 39  // Response Code
#define FIELD_CARD_ACCEPTOR 41 // Card Acceptor Terminal ID
#define FIELD_CURRENCY     49  // Currency Code | Transaction
#define FIELD_MAC          128 // Message Authentication Code

// Flash Memory
#define FLASH_SIZE 4096
#define XOR_KEY 0x5A

// PAN Masking
#define PAN_MASK_CHAR '*'
#define PAN_VISIBLE_FIRST 6
#define PAN_VISIBLE_LAST 4

// Response codes
#define RC_SUCCESS "00"
#define RC_INSUFFICIENT_FUND "51"

// Currency code
#define CC_BRL "986"
#define CC_USD "840"

bool validateLuhn(const char* pcPan);
void maskPan(const char* pcPan, char* pcMaskedPan);

void flashInit();
void flashWrite(uint16_t uiAddr, const uint8_t *puiData, size_t len);
void flashRead(uint16_t uiAddr, uint8_t *puiData, size_t len);
void flashErase();

#endif // BASE_H 