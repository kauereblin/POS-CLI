#include "../include/base.h"

static uint8_t FLASH_MEMORY[FLASH_SIZE];
static bool flashInitialized = false;

bool validateLuhn(const char* pcPan)
{
    int iLen = strlen(pcPan);
    if (!pcPan || iLen < 13 || iLen > 19)
        return false;
    
    int iSum = 0;
    bool bAlternate = false;
    
    for (int i = iLen - 1; i >= 0; i--)
    {
        if (pcPan[i] < '0' || pcPan[i] > '9')
            return false;
        
        int iDigit = pcPan[i] - '0';
        
        if (bAlternate)
        {
            iDigit *= 2;

            if (iDigit > 9)
                iDigit -= 9;
        }

        iSum += iDigit;
        bAlternate = !bAlternate;
    }
    
    return (iSum % 10) == 0;
}


void maskPan(const char* pcPan, char* pcMaskedPan)
{
    if (!pcPan || !pcMaskedPan)
    {
        strcpy(pcMaskedPan, "INVALID");
        return;
    }
    
    int iLen = strlen(pcPan);
    if (iLen < PAN_VISIBLE_FIRST + PAN_VISIBLE_LAST)
    {
        strcpy(pcMaskedPan, pcPan);
        return;
    }
    
    strncpy(pcMaskedPan, pcPan, PAN_VISIBLE_FIRST);
    pcMaskedPan[PAN_VISIBLE_FIRST] = '\0';
    
    for (int i = 0; i < iLen - PAN_VISIBLE_FIRST - PAN_VISIBLE_LAST; i++)
        strcat(pcMaskedPan, "*");
    
    strcat(pcMaskedPan, pcPan + iLen - PAN_VISIBLE_LAST);
}


void flashInit()
{
    if (!flashInitialized)
    {
        memset(FLASH_MEMORY, 0xFF, FLASH_SIZE);
        flashInitialized = true;
    }
}

void flashWrite(uint16_t uiAddr, const uint8_t *puiData, size_t len)
{
    if (!flashInitialized)
        flashInit();
    
    if (uiAddr + len > FLASH_SIZE || !puiData)
        return;
    
    for (size_t i = 0; i < len; i++)
        FLASH_MEMORY[uiAddr + i] = puiData[i] ^ XOR_KEY;
}

void flashRead(uint16_t uiAddr, uint8_t *puiData, size_t len)
{
    if (!flashInitialized || uiAddr + len > FLASH_SIZE || !puiData)
        return;
    
    for (size_t i = 0; i < len; i++)
        puiData[i] = FLASH_MEMORY[uiAddr + i] ^ XOR_KEY;
}

void flashErase()
{
    if (!flashInitialized)
        flashInit();

    memset(FLASH_MEMORY, 0xFF, FLASH_SIZE);
} 