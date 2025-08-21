/*
 * Com.h
 *
 *  Created on: Jul 23, 2024
 *      Author: ASUS
 */

#ifndef INC_COM_H_
#define INC_COM_H_

#include "stdint.h"
#include "string.h"
#include "stdlib.h"
#include "stdio.h"
#include "ctype.h"

#define Total_SIZE 20
#define Mod(x,y)  x=x%y
#define BIT_SET(X,b)    X |= (1 << b)
#define BIT_CLR(X,b)    X &= ~(1 << b)


#define SPACE  ' '       // Whitespace
#define Back   '\b'      // Back space
#define true    1
#define false   0


typedef struct
{
	char      RxBuffer[20];
	char      MainBuffer[20];
	char      ReceiveBuffer[20];
	char      Head;
	uint8_t   Tail;
	uint8_t   OldPos;
	uint8_t   NewPos;
}Parse, *ParsePtr;


typedef struct
{
	float   PV;
	float   MV;
	float   PC;
	float   MC;
}Values, *ValuesPtr;


void RingBuffer(ParsePtr ptrData,uint16_t DMASize,ValuesPtr vData);
void getDataFromBuffer(ParsePtr pData);
void ComDo(ParsePtr pData,ValuesPtr vData);
uint8_t MsgParse(ParsePtr pData,ValuesPtr vData);
void WritetoSTT(char*buff,ValuesPtr vData);
void stringToUpper(char *str);

#endif /* INC_COM_H_ */
