/*
 * Com.c
 *
 *  Created on: Jul 23, 2024
 *      Authors: MERT, SUAT
 */

#include "Com.h"

#include "stm32g4xx_hal.h"  //kullanılan işlemciye göre hal kütüphanesi değiştirilmelidir.
/*****************************************************************************/
char cmdADR[] = {"ADR 6"};
char cmdIDN[] = {"IDN?"};
char cmdSN[]  = {"SN?"};
char cmdRST[] = {"RST"};
char cmdCLS[] = {"CLS"};
char cmdOUT[] = {"OUT 1"};
char cmdSTT[] = {"STT?"};
/*****************************************************************************/
/*****************************************************************************/
const char packetSN[] = "11111-22222\r";
const char packetIDN[] = "TDK LAMBDA G200-25\r";
const char packetOK[] = "OK\r";
const char packetError[] = "C01\r";
/*****************************************************************************/

extern UART_HandleTypeDef huart2;// kullanılan uart hattına göre değiştirilebilir.
extern DMA_HandleTypeDef hdma_usart2_rx;
extern DMA_HandleTypeDef hdma_usart2_tx;

uint8_t isConnected;
char *RxCurrentValue;
char *RxVoltageValue;
uint8_t FR = 0;
uint8_t SR = 4;
uint8_t isOUT = 0;

char bufSend[100];

void RingBuffer(ParsePtr ptrData, uint16_t DMASize, ValuesPtr vData)
{
	stringToUpper(ptrData->RxBuffer);
    ptrData->OldPos = ptrData->NewPos;

    if (ptrData->OldPos + DMASize > Total_SIZE)

    {
        uint8_t datatocopy = Total_SIZE - ptrData->OldPos;
        memcpy(ptrData->MainBuffer + ptrData->OldPos, ptrData->RxBuffer, datatocopy);
        ptrData->OldPos = 0;
        memcpy(ptrData->MainBuffer, ptrData->RxBuffer + datatocopy, DMASize - datatocopy);
        ptrData->NewPos = (DMASize - datatocopy);
    }

    else

    {
        memcpy(ptrData->MainBuffer + ptrData->OldPos, ptrData->RxBuffer, DMASize);
        ptrData->NewPos = DMASize + ptrData->OldPos;
    }

    if (ptrData->Head + DMASize < Total_SIZE)
        ptrData->Head = ptrData->Head + DMASize;
    else
        ptrData->Head = (ptrData->Head + DMASize) % Total_SIZE;

    getDataFromBuffer(ptrData);
    ComDo(ptrData, vData);
}

void getDataFromBuffer(ParsePtr pData)

{

    uint8_t isStart = 0;
    uint8_t isEnd = 0;

    uint16_t StartPos = 0;
    uint16_t EndPos = 0;

    uint16_t RemainData = 0;
    uint16_t CopyRemainLen = 0;

    Mod(pData->Tail, Total_SIZE);

    if (pData->Tail > pData->Head)
    {

        RemainData = Total_SIZE - pData->Tail;
    }

    while (RemainData)
    {

        if (isStart == 0)
        {
            StartPos = pData->Tail;
            CopyRemainLen = (Total_SIZE - StartPos);
            isStart = 1;
        }

        if (pData->MainBuffer[pData->Tail] == 0x0D)
        {
            EndPos = pData->Tail;
            isEnd = 1;
        }

        pData->Tail++;
        RemainData--;

        Mod(pData->Tail, Total_SIZE);
    }

    while (pData->Tail < pData->Head)
    {

        if (isStart == 0)
        {
            StartPos = pData->Tail;
            isStart = 1;
        }

        if (pData->MainBuffer[pData->Tail] == 0x0D)
        {

            EndPos = pData->Tail;
            isEnd = 1;
        }
        pData->Tail++;
        Mod(pData->Tail, Total_SIZE);
    }

    if (isStart && isEnd)
    {

        memset(pData->ReceiveBuffer, 0, Total_SIZE);
        Mod(EndPos, Total_SIZE);
        Mod(StartPos, Total_SIZE);

        if (EndPos > StartPos)
        {
            memcpy(pData->ReceiveBuffer, pData->MainBuffer + StartPos, EndPos - StartPos);
        }
        else
        {
            memcpy(pData->ReceiveBuffer, pData->MainBuffer + StartPos, CopyRemainLen);
            memcpy(pData->ReceiveBuffer + CopyRemainLen, pData->MainBuffer, EndPos);
        }
    }
}

void ComDo(ParsePtr pData, ValuesPtr vData)
{

    if (strcmp(cmdADR, (char *)pData->ReceiveBuffer) == 0)
    {
        isConnected = 1;
        HAL_UART_Transmit_DMA(&huart2, (uint8_t *)packetOK, strlen(packetOK));
        return;
    }

    if (!isConnected)
    {
        return;
    }

    if (strcmp(cmdSTT, (char *)pData->ReceiveBuffer) == 0)
    {

        WritetoSTT(bufSend, vData);
    }

    if (strcmp(cmdIDN, (char *)pData->ReceiveBuffer) == 0)
    {

        HAL_UART_Transmit_DMA(&huart2, (uint8_t *)packetIDN, strlen(packetIDN));
    }

    else if (strcmp(cmdSN, (char *)pData->ReceiveBuffer) == 0)
    {

        HAL_UART_Transmit_DMA(&huart2, (uint8_t *)packetSN, strlen(packetSN));
    }
    else if (MsgParse(pData, vData))
    {
        HAL_UART_Transmit_DMA(&huart2, (uint8_t *)packetOK, strlen(packetOK));
        if (isOUT)
        {
            vData->MV = vData->PV;
            vData->MC = vData->PC;
        }
    }
    else if (strcmp(cmdOUT, (char *)pData->ReceiveBuffer) == 0)
    {
        HAL_UART_Transmit_DMA(&huart2, (uint8_t *)packetOK, strlen(packetOK));
        vData->MV = vData->PV;
        vData->MC = vData->PC;
        isOUT = 1;
        BIT_SET(SR, 0);
    }
    else if (strcmp(cmdRST, (char *)pData->ReceiveBuffer) == 0)
    {
        HAL_UART_Transmit_DMA(&huart2, (uint8_t *)packetOK, strlen(packetOK));
        vData->MV = 0;
        vData->PV = 0;
        vData->MC = 0;
        vData->PC = 0;
        isOUT = 0;
        BIT_CLR(SR, 0);
    }
    else
    {

        HAL_UART_Transmit_DMA(&huart2, (uint8_t *)packetError, strlen(packetError));
    }
}


void stringToUpper(char *str)
{
    int i = 0;
    while (str[i] != '\0')
	 {
        str[i] = toupper(str[i]);
        i++;
    }
}

uint8_t MsgParse(ParsePtr pData, ValuesPtr vData)
{

    if (pData->ReceiveBuffer[0] == 'P' && pData->ReceiveBuffer[1] == 'V')
    {

        RxVoltageValue = strrchr((char *)pData->ReceiveBuffer, SPACE);
        vData->PV = atof((char *)RxVoltageValue);
        return true;
    }
    else if (pData->ReceiveBuffer[0] == 'P' && pData->ReceiveBuffer[1] == 'C')
    {
        RxCurrentValue = strrchr((char *)pData->ReceiveBuffer, SPACE);
        vData->PC = atof((char *)RxCurrentValue);
        return true;
    }

    else
    {
        return false;
    }
}

void WritetoSTT(char *buff, ValuesPtr vData)
{

    sprintf(buff, "MV(%06.2f),PV(%06.2f),MC(%06.3f),PC(%06.3f),SR(%04x),FR(%04x)", vData->MV, vData->PV, vData->MC, vData->PC, SR, FR);
    strncat(buff, "\r", 2);
    HAL_UART_Transmit_DMA(&huart2, (uint8_t *)buff, strlen(buff));
}
