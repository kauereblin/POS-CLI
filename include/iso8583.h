#ifndef ISO8583_H
#define ISO8583_H

#include "base.h"

// ISO 8583 Message Structure
typedef struct {
    uint16_t uiMti;                       // Message Type Indicator
    uint8_t puiBitmap[ISO_BITMAP_SIZE];   // Bitmap
    char ppcFields[ISO_MAX_FIELDS][64];   // Data fields
    size_t pFieldLengths[ISO_MAX_FIELDS]; // Length of each field
    size_t totalLength;                   // Total message length
} iso8583_message_t;

void iso8583InitMessage(iso8583_message_t *psMsg);

void iso8583SetBitmapField(uint8_t *puiBitmap, int iFieldNumber);
bool iso8583IsFieldPresent(const uint8_t *puiBitmap, int iFieldNumber);
void iso8583PrintBitmap(const uint8_t *puiBitmap);

const char* iso8583GetField(const iso8583_message_t *psMsg, int iFieldNumber);
int iso8583SetField(iso8583_message_t *psMsg, int iFieldNumber, const char *pcValue);

int iso8583BuildRequest(iso8583_message_t *psMsg, 
                       const char *pcPan, 
                       const char *pcAmount, 
                       const char *pcTerminalId);

int iso8583BuildResponse(iso8583_message_t *psMsg, 
                        const iso8583_message_t *psRequest, 
                        const char *pcResponseCode);

int iso8583ParseMessage(const uint8_t *puiData, 
                       size_t len, 
                       iso8583_message_t *psMsg);

int iso8583SerializeMessage(const iso8583_message_t *psMsg, 
                           uint8_t *puiBuffer, 
                           size_t uiBufferSize);

void iso8583PrintMessage(const iso8583_message_t *psMsg);

#endif // ISO8583_H 