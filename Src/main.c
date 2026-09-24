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

	/* TEMPORARY: on-board LED LD3 on GPIOB pin 3, driven together with PA4 */
	RCC_AHBENR_REG |= RCC_AHBENR_IOPBEN;
	GPIOB_MODER_REG &= ~DBG_LED_MODER_MASK;
	GPIOB_MODER_REG |= DBG_LED_MODER_OUTPUT;
	GPIOB_OTYPER_REG &= ~DBG_LED_OTYPER_MASK;

	/* Make sure the LED is off after the startup */
	LED_OFF;


  while (1)
  {
	  /*
	   * The input pin is sampled every SAMPLE_PERIOD_MS.
	   * LED changes its state only when the rising edge is detected,
	   * which means at the moment the button is pressed down.
	   */
	  if(edgeDetect((uint8_t)BUTTON_GET_STATE, EDGE_SAMPLES) == RISE)
	  {
		  LED_TOGGLE;
		  DBG_LED_TOGGLE;
	  }

	  //dt - delay between two samples
	  LL_mDelay(SAMPLE_PERIOD_MS);
  }

}

/**
 * @brief  Detects an edge of the input signal with a software debounce.
 *
 *         The new state of the pin has to be read "samples" times in a row,
 *         only then it is taken as a valid edge. A single different reading
 *         (contact bounce) restarts the counting, so a bouncing signal
 *         like 0,1,1,1,0,1 does not produce an edge.
 *
 * @param  pin_state  current state of the input pin - "0" or "1"
 * @param  samples    how many times in a row the new state must be read
 * @retval EDGE_TYPE  NONE, RISE or FALL
 */
EDGE_TYPE edgeDetect(uint8_t pin_state, uint8_t samples)
{
	//state of the pin that was already confirmed by the previous call(s)
	static uint8_t confirmed_state = 0;
	//state that is being counted right now
	static uint8_t candidate_state = 0;
	//how many times in a row the candidate state was read
	static uint8_t counter = 0;

	EDGE_TYPE edge = NONE;

	//accept any non-zero value as logical "1"
	pin_state = (pin_state != 0) ? 1 : 0;

	//at least one reading is always needed
	if(samples == 0)
	{
		samples = 1;
	}

	if(pin_state == confirmed_state)
	{
		//nothing changed on the input, the counting starts from the beginning
		counter = 0;
	}
	else
	{
		if(pin_state == candidate_state)
		{
			//the same new state as the previous reading -> keep counting
			counter++;
		}
		else
		{
			//first reading of the new state
			candidate_state = pin_state;
			counter = 1;
		}

		if(counter >= samples)
		{
			//the new state held long enough, the edge is valid
			edge = (pin_state == 1) ? RISE : FALL;

			confirmed_state = pin_state;
			counter = 0;
		}
	}

	return edge;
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
