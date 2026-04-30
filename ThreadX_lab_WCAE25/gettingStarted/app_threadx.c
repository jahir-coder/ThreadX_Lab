/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    app_threadx.c
  * @author  MCD Application Team
  * @brief   ThreadX applicative file
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2021 STMicroelectronics.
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
TX_THREAD     Urgent;
TX_THREAD     Routine;
TX_MUTEX      Processor;

char buffer[1024];
uint8_t tracex_buffer[64000] __attribute__ ((section (".trace")));
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN PFP */
/* Define thread prototypes. */
void    Urgent_entry(ULONG thread_input);
void    Routine_entry(ULONG thread_input);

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

  	 CHAR* Urgent_stack_ptr;
     CHAR* Routine_stack_ptr;


     /* Allocate the stack for the Urgent thread.  */
     tx_byte_allocate(byte_pool, (VOID**)&Urgent_stack_ptr,
         STACK_SIZE, TX_NO_WAIT);

     /* Create the Urgent thread.  */
     tx_thread_create(&Urgent, "Urgent",
         Urgent_entry, 0,
         Urgent_stack_ptr,
		 STACK_SIZE,
		 5,
		 5,
         TX_NO_TIME_SLICE,
		 TX_AUTO_START);

     /* Allocate the stack for the Routine thread.  */
     tx_byte_allocate(byte_pool, (VOID**)&Routine_stack_ptr,
         STACK_SIZE, TX_NO_WAIT);

     /* Create the Routine thread.  */
     tx_thread_create(&Routine, "Routine",
         Routine_entry, 1, Routine_stack_ptr,
         STACK_SIZE, 15, 15,
         TX_NO_TIME_SLICE, TX_AUTO_START);

     /* Create the mutex used by both threads  */
     tx_mutex_create(&Processor, "Processor", TX_NO_INHERIT);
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

/* Entry function definition of Urgent
   it has a higher priority than Routine */
void  Urgent_entry(ULONG thread_input)
{
    ULONG current_time;
    while (1)
    {
        /* Activity 1:  2 timer ticks  *** preparation ****/
        tx_thread_sleep(2);

        /* Activity 2:  4 timer ticks  *** critical section *** */
        /* Get the mutex with suspension */
        tx_mutex_get(&Processor, TX_WAIT_FOREVER);
        tx_thread_sleep(4);
        /* Release the mutex */
        tx_mutex_put(&Processor);

        current_time = tx_time_get();
        sprintf(buffer, "\r\nCurrent Time: %5lu  Urgent Thread finished a cycle...\n\r", current_time);
        putsUSART1(buffer);
    }
}

/****************************************************/

/* Entry function definition of Routine
   it has a lower priority than Urgent */

void  Routine_entry(ULONG thread_input)
{
    ULONG current_time;
    while (1)
    {
        /* Activity 3: 2 timer ticks  *** preparation ***  */
        /* Get the mutex with suspension */
        tx_thread_sleep(2);

        /* Activity 4: 7 timer ticks *** critical section *** */
        /* Get the mutex with suspension */
        /******* complete Activity 4 here -- use Activity 2 as a guide *****/





        current_time = tx_time_get();
        sprintf(buffer, "\r\nCurrent Time: %5lu  Routine Thread finished a cycle...\n\r", current_time);
        putsUSART1(buffer);
    }
}


/* USER CODE END 1 */
