/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32g4xx_hal.h"
#include "stm32g4xx_ll_hrtim.h"
#include "stm32g4xx_ll_tim.h"
#include "stm32g4xx_ll_bus.h"
#include "stm32g4xx_ll_cortex.h"
#include "stm32g4xx_ll_rcc.h"
#include "stm32g4xx_ll_system.h"
#include "stm32g4xx_ll_utils.h"
#include "stm32g4xx_ll_pwr.h"
#include "stm32g4xx_ll_gpio.h"
#include "stm32g4xx_ll_dma.h"

#include "stm32g4xx_ll_exti.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
//#include "pspwm.h"
/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

#define	U2RxLength		20
#define	U2TxLength		20
#define	Q1Q2DutyMax		27200		//TA1 - TB2
#define	Q1Q2DutyMin		0
#define	Q3Q4DutyMax		25000		//TB1 - TA2
#define	Q3Q4DutyMin		29920
#define	KeyBounceDuration		10			//Timer4 kesme 10ms ise 10msx10 = 100ms bounce süresi ver
#define IoCalSampleNum			16			//Io kalibrasyonunun ortalaması için kaç örnek aldın?
#define	IoAx					109.2267			// y = Ax + B
#define	IoB						0			// y = Ax + B


struct sPSPWM
{
	uint8_t 	UART2RxStr[U2RxLength];
	uint8_t 	UART2TxStr[U2RxLength];
	uint8_t 	RxCmplt;
	uint8_t 	Timer1sCmplt;
	uint8_t		ConverterOutEnable;
	uint16_t	Duty;
	uint16_t	Q1Q2Duty;
	uint16_t	Q3Q4Duty;
	uint16_t	NewQ1Q2Duty;
	uint16_t	NewQ3Q4Duty;
	uint16_t	ADC_Val_Vout;
	uint16_t	ADC_Val_Iout;
	uint16_t	ADC_Val_Vin;
	uint32_t	ADC_Buffer[3];
	uint8_t		But1Pressed;
	uint8_t		But2Pressed;
	uint8_t		But1KBCounter;				// But1 için KeyBounce sayacı
	uint8_t		But2KBCounter;				// But2 için KeyBounce sayacı
	uint32_t	IoCurrentOffset;				// ACS770 offset atmak için
	uint8_t		IoCurrentCalibrated;		// eğer kalibrasyonlu ise 1
	uint8_t		IoCalSampleCounter;			//
	float		Io;
	float		Vin;
	float		Vo;
} ;

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

void OLED_Progress(void);
void Init_All_Periph(void);
void ADCRead(void);

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define VinP_Pin GPIO_PIN_0
#define VinP_GPIO_Port GPIOC
#define VinN_Pin GPIO_PIN_1
#define VinN_GPIO_Port GPIOC
#define Iout_Pin GPIO_PIN_1
#define Iout_GPIO_Port GPIOA
#define Ics_Pin GPIO_PIN_1
#define Ics_GPIO_Port GPIOB
#define OLED_DC_Pin GPIO_PIN_10
#define OLED_DC_GPIO_Port GPIOB
#define OLED_RST_Pin GPIO_PIN_12
#define OLED_RST_GPIO_Port GPIOB
#define OLED_CS_Pin GPIO_PIN_13
#define OLED_CS_GPIO_Port GPIOB
#define Vosense_Pin GPIO_PIN_14
#define Vosense_GPIO_Port GPIOB
#define BUT2DEC_Pin GPIO_PIN_10
#define BUT2DEC_GPIO_Port GPIOC
#define BUT1INC_Pin GPIO_PIN_11
#define BUT1INC_GPIO_Port GPIOC
#define LED1_Pin GPIO_PIN_12
#define LED1_GPIO_Port GPIOC
#define LED2_Pin GPIO_PIN_2
#define LED2_GPIO_Port GPIOD

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
