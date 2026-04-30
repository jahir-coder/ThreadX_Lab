/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    app_threadx.c
  * @author  MCD Application Team
  * @brief   ThreadX applicative file
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2020-2021 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "app_threadx.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include "main.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define     STACK_SIZE         1024
#define		TRACEX_BUFFER_SIZE	64000
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN PV */
extern UART_HandleTypeDef huart1;

/* Define the ThreadX object control blocks */
TX_THREAD     Thread1;
TX_THREAD     Thread2;

char buffer[1024];
uint8_t tracex_buffer[64000] __attribute__ ((section (".trace")));

/*
 *  To-do list 1
 *	Declare an array of strings variable called dispStr (array size is 2)
 *	and initialize these 2 elements with
 *	"\r\n Thread1_entry\n\r" and "\r\n Thread2_entry\n\r", respectively.
 * */


/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN PFP */
void putchUSART1 (char ch);
void putsUSART1 (char* ch);

void    Thread_entry(ULONG thread_input);
/* USER CODE END PFP */

/**
  * @brief  Application ThreadX Initialization.
  * @param memory_ptr: memory pointer
  * @retval int
  */
UINT App_ThreadX_Init(VOID *memory_ptr)
{
  UINT ret = TX_SUCCESS;
  /* USER CODE BEGIN App_ThreadX_MEM_POOL */
  TX_BYTE_POOL *byte_pool = (TX_BYTE_POOL*)memory_ptr;
  /* USER CODE END App_ThreadX_MEM_POOL */

  /* USER CODE BEGIN App_ThreadX_Init */
	 CHAR* Thread1_stack_ptr;
  CHAR* Thread2_stack_ptr;

  /* Allocate the stack for the thread1.  */
  ret = tx_byte_allocate(byte_pool, (VOID**)&Thread1_stack_ptr,
      STACK_SIZE, TX_NO_WAIT);

  /* Create thread1.  */
  if(ret == TX_SUCCESS)
  {
	  /* To-do list 2
	   * Create a thread of priority 15,
	   * Pointer to the TCB of this thread is Thread1
	   * THread name is "Thread1"
	   * Entry point is “Thread_entry"
	   * Value passed to the entry function is 0x0,
	   * starting at address &Thread1_stack_ptr,
	   * stack area is 1024 bytes in size,
	   * preemption-threshold value is the same as priority,
	   * disable time-slicing.
	   * Thread starts immediately upon the creation
	   * */


  }

  /* Allocate the stack for the thread2.  */
  ret = tx_byte_allocate(byte_pool, (VOID**)&Thread2_stack_ptr,
      STACK_SIZE, TX_NO_WAIT);

  /* Create thread2.  */
  if(ret == TX_SUCCESS)
  {
	  /* To-do list 3
	   * Create a thread of priority 10,
	   * Pointer to the TCB of this thread is Thread2
	   * THread name is "Thread2"
	   * Entry point is “Thread_entry"
	   * Value passed to the entry function is 0x1,
	   * starting at address &Thread2_stack_ptr,
	   * stack area is 1024 bytes in size,
	   * preemption-threshold value is the same as priority,
	   * disable time-slicing,
	   * Thread starts immediately upon the creation
	   * */



  }

  tx_trace_enable(&tracex_buffer, TRACEX_BUFFER_SIZE, 30);
  /* USER CODE END App_ThreadX_Init */

  return ret;
}

  /**
  * @brief  Function that implements the kernel's initialization.
  * @param  None
  * @retval None
  */
void MX_ThreadX_Init(void)
{
  /* USER CODE BEGIN  Before_Kernel_Start */

  /* USER CODE END  Before_Kernel_Start */

  tx_kernel_enter();

  /* USER CODE BEGIN  Kernel_Start_Error */

  /* USER CODE END  Kernel_Start_Error */
}

/* USER CODE BEGIN 1 */

void putchUSART1 (char ch)
{
  /* Place your implementation of fputc here */
  /* e.g. write a character to the serial port and Loop until the end of transmission */
  while (HAL_OK != HAL_UART_Transmit(&huart1, (uint8_t *) &ch, 1, 30000))
  {
    ;
  }
}

void putsUSART1 (char* ptr)
{
	while(*ptr)
	{
		putchUSART1(*ptr++);
	}
}

void  Thread_entry(ULONG thread_input)
{
    while (1)
    {
    	//Note: if your string array variable has a different name from dispStr, please
	// that variable name here. 
        sprintf(buffer, dispStr[thread_input]);
         putsUSART1(buffer);
         HAL_Delay(1000);
         /*
          * To-do list 4
          * Suspend current thread for 20 time ticks
          * */


    }
}

/* USER CODE END 1 */
