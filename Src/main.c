/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2019 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "assignment.h"

int main(void)
{
  /*
   *  DO NOT WRITE TO THE WHOLE REGISTER!!!
   *  Write to the bits, that are meant for change.
   */
   
  //Systick init
  LL_Init1msTick(8000000);
  LL_SYSTICK_SetClkSource(LL_SYSTICK_CLKSOURCE_HCLK);
  LL_SetSystemCoreClock(8000000);	

  /*
   * TASK - configure MCU peripherals so that button state can be read and LED will blink.
   * Button must be connected to the GPIO port A and its pin 3.
   * LED must be connected to the GPIO port A and its pin 4.
   *
   * In header file "assignment.h" define macros for MCU registers access and LED blink application.
   * Code in this file must use these macros for the peripherals setup.
   * Code of the LED blink application is already given so just the macros used in the application must be defined.
   */


  /* Enable clock for GPIO port A*/

	//RCC AHBENR register, set IOPAEN bit (17)
	RCC_AHBENR_REG |= RCC_AHBENR_IOPAEN;


  /* GPIOA pin 3 and 4 setup */

	/* GPIO MODER register */
	//Set input mode (00) for pin 3 - button
	GPIOA_MODER_REG &= ~BUTTON_MODER_MASK;
	//Set general purpose output mode (01) for pin 4 - LED
	GPIOA_MODER_REG &= ~LED_MODER_MASK;
	GPIOA_MODER_REG |= LED_MODER_OUTPUT;

	/* GPIO OTYPER register */
	//Set push-pull output type (0) for pin 4
	GPIOA_OTYPER_REG &= ~LED_OTYPER_MASK;

	/* GPIO OSPEEDER register */
	//Set low speed (00) for pin 4
	GPIOA_OSPEEDER_REG &= ~LED_OSPEEDER_MASK;

	/* GPIO PUPDR register */
	//Set pull-up (01) for pin 3 - button is wired to GND, idle state must be "1"
	GPIOA_PUPDR_REG &= ~BUTTON_PUPDR_MASK;
	GPIOA_PUPDR_REG |= BUTTON_PUPDR_PULLUP;
	//Set no pull-up, no pull-down (00) for pin 4
	GPIOA_PUPDR_REG &= ~LED_PUPDR_MASK;

	/* Make sure the LED is off after the startup */
	LED_OFF;


  while (1)
  {
	  if(BUTTON_GET_STATE)
	  {
		  // 0.25s delay
		  LL_mDelay(250);
		  LED_ON;
		  // 0.25s delay
		  LL_mDelay(250);
		  LED_OFF;
	  }
	  else
	  {
		  // 1s delay
		  LL_mDelay(1000);
		  LED_ON;
		  // 1s delay
		  LL_mDelay(1000);
		  LED_OFF;
	  }
  }

}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */

  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(char *file, uint32_t line)
{ 
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     tex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
