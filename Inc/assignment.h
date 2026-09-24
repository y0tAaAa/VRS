/*
 * assignment.h
 *
 *  Created on: 27. 9. 2020
 *      Author: Stancoj
 */

#ifndef ASSIGNMENT_H_
#define ASSIGNMENT_H_

/**
 * 		This header file provides macros to the MCU's registers required for this assignment.
 * 		Your task is to provide their actual implementation so you can use them in application in "main.c"
 * 		and make your "LED blink" application code readable and great again!
 */

/* Pin numbers used by the application */
#define BUTTON_PIN				3U			// button  -> GPIOA pin 3
#define LED_PIN					4U			// LED     -> GPIOA pin 4

/* General purpose input output port A macros */
//GPIOA peripheral base address
#define	GPIOA_BASE_ADDR			(uint32_t)(0x48000000U)
//MODER register
#define	GPIOA_MODER_REG			*(volatile uint32_t *)(GPIOA_BASE_ADDR + 0x00U)
//OTYPER register
#define	GPIOA_OTYPER_REG		*(volatile uint32_t *)(GPIOA_BASE_ADDR + 0x04U)
//OSPEEDER register
#define GPIOA_OSPEEDER_REG		*(volatile uint32_t *)(GPIOA_BASE_ADDR + 0x08U)
//PUPDR register
#define GPIOA_PUPDR_REG			*(volatile uint32_t *)(GPIOA_BASE_ADDR + 0x0CU)
//IDR register
#define GPIOA_IDR_REG			*(volatile uint32_t *)(GPIOA_BASE_ADDR + 0x10U)
//ODR register
#define GPIOA_ODR_REG			*(volatile uint32_t *)(GPIOA_BASE_ADDR + 0x14U)
//BSRR register
#define GPIOA_BSRR_REG			*(volatile uint32_t *)(GPIOA_BASE_ADDR + 0x18U)
//BRR register
#define GPIOA_BRR_REG			*(volatile uint32_t *)(GPIOA_BASE_ADDR + 0x28U)

/*Reset clock control register macros */
//RCC base address
#define	RCC_BASE_ADDR			(uint32_t)(0x40021000U)
//AHBEN register
#define	RCC_AHBENR_REG			*(volatile uint32_t *)(RCC_BASE_ADDR + 0x14U)
//IOPAEN bit - GPIO port A clock enable
#define RCC_AHBENR_IOPAEN		(uint32_t)(1U << 17U)

/* Bit masks for the GPIOA pins setup */
//2-bit fields (MODER, OSPEEDR, PUPDR) -> pin number * 2
#define LED_MODER_OUTPUT		(uint32_t)(0x1U << (LED_PIN * 2U))		// 01 - general purpose output
#define LED_MODER_MASK			(uint32_t)(0x3U << (LED_PIN * 2U))
#define LED_OTYPER_MASK			(uint32_t)(0x1U << LED_PIN)				// 0  - push-pull
#define LED_OSPEEDER_MASK		(uint32_t)(0x3U << (LED_PIN * 2U))		// 00 - low speed
#define LED_PUPDR_MASK			(uint32_t)(0x3U << (LED_PIN * 2U))		// 00 - no pull-up, no pull-down

#define BUTTON_MODER_MASK		(uint32_t)(0x3U << (BUTTON_PIN * 2U))	// 00 - input mode
#define BUTTON_PUPDR_MASK		(uint32_t)(0x3U << (BUTTON_PIN * 2U))
#define BUTTON_PUPDR_PULLUP		(uint32_t)(0x1U << (BUTTON_PIN * 2U))	// 01 - pull-up

/* LED and button macros */
#define LED_ON					GPIOA_BSRR_REG = (uint32_t)(1U << LED_PIN)
#define LED_OFF					GPIOA_BRR_REG  = (uint32_t)(1U << LED_PIN)

//button is wired between the pin and GND -> pressed button reads as logical "0"
#define BUTTON_GET_STATE		(!(GPIOA_IDR_REG & (uint32_t)(1U << BUTTON_PIN)))

//LED changes its state: On -> Off, Off -> On
#define LED_TOGGLE				GPIOA_ODR_REG ^= (uint32_t)(1U << LED_PIN)


/* Edge detection - assignment 2 */

//how many identical readings in a row confirm the new pin state
#define EDGE_SAMPLES			(uint8_t)5U
//dt - period between two readings of the input pin [ms]
//EDGE_SAMPLES * SAMPLE_PERIOD_MS = 25 ms, long enough to filter the contact bounce
#define SAMPLE_PERIOD_MS		(uint32_t)5U

//detected edge of the input signal
typedef enum
{
	NONE = 0,		// no edge was detected
	RISE = 1,		// rising edge  - "0" changed to "1"
	FALL = 2		// falling edge - "1" changed to "0"
}EDGE_TYPE;

/**
 * @brief  Detects an edge of the input signal with a software debounce.
 * @param  pin_state  current state of the input pin - "0" or "1"
 * @param  samples    how many times in a row the new state must be read
 *                    so that it is taken as an edge
 * @retval EDGE_TYPE  NONE, RISE or FALL
 */
EDGE_TYPE edgeDetect(uint8_t pin_state, uint8_t samples);


/* ---------------------------------------------------------------------------
 * TEMPORARY DIAGNOSTIC CODE - not a part of the assignment.
 * The on-board LED LD3 of the NUCLEO-F303K8 is wired to GPIOB pin 3, while the
 * assignment requires GPIOA pin 4, where nothing is fitted on the board.
 * Both LEDs are driven together, so the application can be checked
 * without the breadboard.
 * -------------------------------------------------------------------------*/
#define DBG_LED_PIN				3U

#define GPIOB_BASE_ADDR			(uint32_t)(0x48000400U)
#define GPIOB_MODER_REG			*(volatile uint32_t *)(GPIOB_BASE_ADDR + 0x00U)
#define GPIOB_OTYPER_REG		*(volatile uint32_t *)(GPIOB_BASE_ADDR + 0x04U)
#define GPIOB_ODR_REG			*(volatile uint32_t *)(GPIOB_BASE_ADDR + 0x14U)

#define RCC_AHBENR_IOPBEN		(uint32_t)(1U << 18U)

#define DBG_LED_MODER_OUTPUT	(uint32_t)(0x1U << (DBG_LED_PIN * 2U))
#define DBG_LED_MODER_MASK		(uint32_t)(0x3U << (DBG_LED_PIN * 2U))
#define DBG_LED_OTYPER_MASK		(uint32_t)(0x1U << DBG_LED_PIN)

#define DBG_LED_TOGGLE			GPIOB_ODR_REG ^= (uint32_t)(1U << DBG_LED_PIN)

#endif /* ASSIGNMENT_H_ */
