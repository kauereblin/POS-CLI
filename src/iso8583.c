#include "../include/iso8583.h"

void iso8583InitMessage(iso8583_message_t *psMsg)
{
    if (!psMsg)
        return;
    
    memset(psMsg, 0, sizeof(iso8583_message_t));
    psMsg->uiMti = 0;
    psMsg->totalLength = 0;
}

void iso8583SetBitmapField(uint8_t *puiBitmap, int iFieldNumber)
{
    if (!puiBitmap || iFieldNumber < 1 || iFieldNumber > 128)
        return;
    
    int iByteIndex = (iFieldNumber - 1) / 8;
    int iBitIndex = 7 - ((iFieldNumber - 1) % 8);
    
    if (iByteIndex < ISO_BITMAP_SIZE)
        puiBitmap[iByteIndex] |= (1 << iBitIndex);
}

bool iso8583IsFieldPresent(const uint8_t *puiBitmap, int iFieldNumber)
{
    if (!puiBitmap || iFieldNumber < 1 || iFieldNumber > 128)
        return false;
    
    int iByteIndex = (iFieldNumber - 1) / 8;
    int iBitIndex = 7 - ((iFieldNumber - 1) % 8);
    
    if (iByteIndex < ISO_BITMAP_SIZE)
        return (puiBitmap[iByteIndex] & (1 << iBitIndex)) != 0;
    
    return false;
}

void iso8583PrintBitmap(const uint8_t *puiBitmap)
{
    printf("Bitmap: ");
    for (int i = 0; i < ISO_BITMAP_SIZE; i++)
        printf("%02X ", puiBitmap[i]);
    printf("\n");
    
    printf("Campos presentes: ");
    for (int iField = 1; iField <= 64; iField++)
    {
        if (iso8583IsFieldPresent(puiBitmap, iField))
            printf("%d ", iField);
    }

    printf("\n");
}

const char* iso8583GetField(const iso8583_message_t *psMsg, int iFieldNumber)
{
    if (!psMsg || iFieldNumber < 1 || iFieldNumber >= ISO_MAX_FIELDS)
        return NULL;
    
    if (iso8583IsFieldPresent(psMsg->puiBitmap, iFieldNumber))
        return psMsg->ppcFields[iFieldNumber];
    
    return NULL;
}

int iso8583SetField(iso8583_message_t *psMsg, int iFieldNumber, const char *pcValue)
{
    if (!psMsg || !pcValue || iFieldNumber < 1 || iFieldNumber >= ISO_MAX_FIELDS)
        return -1;
    
    size_t len = strlen(pcValue);
    if (len >= sizeof(psMsg->ppcFields[iFieldNumber]))
        return -1;
    
    strcpy(psMsg->ppcFields[iFieldNumber], pcValue);
    psMsg->pFieldLengths[iFieldNumber] = len;
    iso8583SetBitmapField(psMsg->puiBitmap, iFieldNumber);
    
    return 0;
}

int iso8583BuildRequest(iso8583_message_t *psMsg, const char *pcPan, const char *pcAmount, const char *pcTerminalId)
{
    if (!psMsg || !pcPan || !pcAmount || !pcTerminalId)
        return -1;

    // Validate PAN
    if (!validateLuhn(pcPan) || atoi(pcAmount) <= 0 || strlen(pcTerminalId) == 0)
        return -1;

    iso8583InitMessage(psMsg);
    psMsg->uiMti = MTI_REQUEST;

    iso8583SetField(psMsg, FIELD_PAN, pcPan);
    iso8583SetField(psMsg, FIELD_PROC_CODE, "000000"); // Purchase
    iso8583SetField(psMsg, FIELD_AMOUNT, pcAmount);

    // Set transmission date/time (MMDDhhmmss)
    time_t now = time(NULL);
    struct tm *ptmInfo = localtime(&now);
    char pcTransmissionTime[11];
    snprintf(pcTransmissionTime, sizeof(pcTransmissionTime), 
             "%02d%02d%02d%02d%02d",
             ptmInfo->tm_mon + 1, ptmInfo->tm_mday,
             ptmInfo->tm_hour, ptmInfo->tm_min, ptmInfo->tm_sec);
    iso8583SetField(psMsg, FIELD_TRANSMISSION, pcTransmissionTime);

    // Set Systems Trace Audit Number
    static uint32_t uiStanCounter = 1;
    char pcStan[7];
    snprintf(pcStan, sizeof(pcStan), "%06d", uiStanCounter++);
    iso8583SetField(psMsg, FIELD_STAN, pcStan);

    // Set local transaction time (hhmmss)
    char pcLocalTime[7];
    snprintf(pcLocalTime, sizeof(pcLocalTime), "%02d%02d%02d",
             ptmInfo->tm_hour, ptmInfo->tm_min, ptmInfo->tm_sec);
    iso8583SetField(psMsg, FIELD_TIME, pcLocalTime);

    // Set Retrieval Reference Number
    iso8583SetField(psMsg, FIELD_RRN, pcStan);

    // Set terminal ID
    iso8583SetField(psMsg, FIELD_CARD_ACCEPTOR, pcTerminalId);

    // Set currency code (BRL)
    iso8583SetField(psMsg, FIELD_CURRENCY, CC_BRL);

    // Set Message Authentication Code
    iso8583SetField(psMsg, FIELD_MAC, "0000000000000000");

    return 0;
}

int iso8583BuildResponse(iso8583_message_t *psMsg, const iso8583_message_t *psRequest, const char *pcResponseCode)
{
    if (!psMsg || !psRequest || !pcResponseCode)
        return -1;
    
    iso8583InitMessage(psMsg);
    psMsg->uiMti = MTI_RESPONSE;
    
    memcpy(psMsg->puiBitmap, psRequest->puiBitmap, ISO_BITMAP_SIZE);
    
    for (int idxField = 1; idxField < ISO_MAX_FIELDS; idxField++)
    {
        if (iso8583IsFieldPresent(psRequest->puiBitmap, idxField))
        {
            const char *pcFieldValue = iso8583GetField(psRequest, idxField);
            if (pcFieldValue)
                iso8583SetField(psMsg, idxField, pcFieldValue);
        }
    }
    
    iso8583SetField(psMsg, FIELD_RESPONSE_CODE, pcResponseCode);
    
    return 0;
}

int iso8583SerializeMessage(const iso8583_message_t *psMsg, uint8_t *puiBuffer, size_t bufferSize)
{
    if (!psMsg || !puiBuffer || bufferSize < ISO_MAX_MESSAGE_SIZE)
        return -1;
    
    size_t offset = 0;
    
    int iWritten = snprintf((char*)puiBuffer + offset, bufferSize - offset, "%04d", psMsg->uiMti);
    if (iWritten < 0 || (size_t)iWritten >= bufferSize - offset)
        return -1;
    
    offset += iWritten;
    
    for (int idxBit = 0; idxBit < ISO_BITMAP_SIZE; idxBit++)
    {
        if (offset + 2 >= bufferSize)
            return -1;
        
        iWritten = snprintf((char*)puiBuffer + offset, 3, "%02X", psMsg->puiBitmap[idxBit]);
        offset += 2;
    }
    
    for (int idxField = 1; idxField < ISO_MAX_FIELDS; idxField++)
    {
        if (iso8583IsFieldPresent(psMsg->puiBitmap, idxField))
        {
            const char *pcFieldValue = iso8583GetField(psMsg, idxField);
            if (pcFieldValue)
            {
                size_t fieldLen = strlen(pcFieldValue);
                
                if (offset + 2 >= bufferSize)
                    return -1;
                
                // Field length (2-digit hex)
                iWritten = snprintf((char*)puiBuffer + offset, 3, "%02X", (int)fieldLen);
                offset += 2;
                
                if (offset + fieldLen >= bufferSize)
                    return -1;
                
                memcpy(puiBuffer + offset, pcFieldValue, fieldLen);
                offset += fieldLen;
            }
        }
    }
    
    return offset;
}

int iso8583ParseMessage(const uint8_t *puiData, size_t len, iso8583_message_t *psMsg)
{
    if (!puiData || !psMsg || len < 4)
        return -1;
    
    iso8583InitMessage(psMsg);
    size_t offset = 0;
    
    char pcMti[5];
    memcpy(pcMti, puiData + offset, 4);
    pcMti[4] = '\0';
    psMsg->uiMti = (uint16_t)atoi(pcMti);
    offset += 4;
    
    for (int idxBit = 0; idxBit < ISO_BITMAP_SIZE && offset + 1 < len; idxBit++)
    {
        char pcHexByte[3];
        pcHexByte[0] = puiData[offset];
        pcHexByte[1] = puiData[offset + 1];
        pcHexByte[2] = '\0';

        psMsg->puiBitmap[idxBit] = (uint8_t)strtol(pcHexByte, NULL, 16);
        offset += 2;
    }
    
    for (int idxField = 1; idxField < ISO_MAX_FIELDS && offset < len; idxField++)
    {
        if (iso8583IsFieldPresent(psMsg->puiBitmap, idxField))
        {
            if (offset + 2 > len)
                return -1;
            
            char pcLen[3];
            pcLen[0] = puiData[offset];
            pcLen[1] = puiData[offset + 1];
            pcLen[2] = '\0';

            int iFieldLen = strtol(pcLen, NULL, 16);
            offset += 2;
            
            if (offset + iFieldLen > len)
                return -1;
            
            memcpy(psMsg->ppcFields[idxField], puiData + offset, iFieldLen);
            psMsg->ppcFields[idxField][iFieldLen] = '\0';
            psMsg->pFieldLengths[idxField] = iFieldLen;
            offset += iFieldLen;
        }
    }
    
    psMsg->totalLength = offset;
    return offset;
}

void iso8583PrintMessage(const iso8583_message_t *psMsg)
{
    if (!psMsg)
        return;
    
    printf("\n=== Mensagem ISO 8583 ===\n");
    printf("MTI: %04d\n", psMsg->uiMti);
    iso8583PrintBitmap(psMsg->puiBitmap);
    
    printf("Campos:\n");
    for (int i = 1; i < ISO_MAX_FIELDS; i++)
    {
        if (iso8583IsFieldPresent(psMsg->puiBitmap, i))
        {
            const char *pcValue = iso8583GetField(psMsg, i);
            if (pcValue)
                printf("\tCampo %d: %s\n", i, pcValue);
        }
    }

    printf("=======================\n");
} 