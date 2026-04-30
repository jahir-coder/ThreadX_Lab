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
extern UART_HandleTypeDef huart1;

/* USER CODE BEGIN PV */
/* To-do list 1: Define two ThreadX object control blocks for following two threads
 * 		1. Speedy_Thread
 * 		2. Slow_Thread
 * */




/* To-do list 2: Define a Mutex object control blocks called my_mutex, 
 * Its data type is TX_MUTEX. 
 * */



char buffer[1024];
uint8_t tracex_buffer[64000] __attribute__ ((section (".trace")));

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN PFP */
void putchUSART1 (char ch);
void putsUSART1 (char* ch);

/* To-do list 3: Define entry function prototypes for two threads as in lab2
 * 1. Speedy_Thread_entry
 * 2. Slow_Thread_entry
 * */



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
  CHAR* Speedy_stack_ptr;
  CHAR* Slow_stack_ptr;

  /* Allocate the stack for the Speedy_Thread.  */
  ret = tx_byte_allocate(byte_pool, (VOID**)&Speedy_stack_ptr,
      STACK_SIZE, TX_NO_WAIT);

  /* Create Speedy_Thread.  */
  if(ret == TX_SUCCESS)
  {
	  /* To-do list 4
	   * Create a thread of priority 5,
	   * param1: Pointer to the TCB of this thread is &Speedy_Thread
	   * param2: Thread name is "Speedy_Thread"
	   * param3: Entry point is Speedy_Thread_entry
	   * param4: Value passed to the entry function is 0x0,
	   * param5: starting at address Speedy_stack_ptr,
	   * param6: stack area is 1024 bytes in size,
	   * param7: thread priority is 5
	   * param8: preemption-threshold value is the same as priority,
	   * param9: disable time-slicing.
	   * param10: Thread starts immediately upon the creation
	   * */




  }

  /* Allocate the stack for the Slow_Thread.  */
  ret = tx_byte_allocate(byte_pool, (VOID**)&Slow_stack_ptr,
      STACK_SIZE, TX_NO_WAIT);

  /* Create Slow_Thread.  */
  if(ret == TX_SUCCESS)
  {
	  /* To-do list 5
	   * Create a thread of priority 15,
	   * param1: Pointer to the TCB of this thread is &Slow_Thread
	   * param2: Thread name is "Slow_Thread"
	   * param3: Entry point is Slow_Thread_entry
	   * param4: Value passed to the entry function is 0x0,
	   * param5: starting at address Slow_stack_ptr,
	   * param6: stack area is 1024 bytes in size,
	   * param7: thread priority is 15
	   * param8: preemption-threshold value is the same as priority,
	   * param9: disable time-slicing.
	   * param10: Thread starts immediately upon the creation
	   * */




  }

  /*
   * To-do list 6
   * Create the mutex called my_mutex used by both threads
   * param1: pointer to the MCB of this mutex is &my_mutex
   * param2: Mutex name is "my_mutex"
   * param3: Priority inheritance option is TX_NO_INHERIT
   * */
 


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

/* Entry function definition of the "Speedy_Thread"
   it has a higher priority than the "Slow_Thread" */

void  Speedy_Thread_entry(ULONG thread_input)
{

ULONG current_time;

   while (1)
   {
      /* Activity 1:  2 timer-ticks */
      tx_thread_sleep(2);

      /* Get the mutex with FOREVER suspension */
      /*
        * To-do list 7
        * Call tx_mutex_get() to obtain exclusive ownership of the mutex.
        * param1 - pointer to the MCB of my_mutex
        * param2 - TX_WAIT_FOREVER - suspend forever until the mutex is available
        * */



      /* Activity 2:  5 timer-ticks  *** critical section *** */
      tx_thread_sleep(5);

      /* Release the mutex */
      /*
        * To-do list 8
        * Call tx_mutex_put() to release ownership of the mutex.
        * param1 - pointer to the MCB of my_mutex
        * */



      /* Activity 3:  4 timer-ticks */
      tx_thread_sleep(4);

      /* Get the mutex with suspension */
      /*
        * To-do list 9
        * Call tx_mutex_get() to obtain exclusive ownership of the mutex.
        * same parameter settings as List 7
        * */




      /* Activity 4:  3 timer-ticks  *** critical section *** */
      tx_thread_sleep(3);

      /* Release the mutex */
      /*
       * To-do list 10
       * Call tx_mutex_put() to release ownership of the mutex.
       * same parameter settings as List 8
       * */



      current_time = tx_time_get();
      sprintf(buffer, "Current Time: %5lu  Speedy_Thread finished a cycle...\n",
              current_time);
       putsUSART1(buffer);
   }
}

/****************************************************/

/* Entry function definition of the "Slow_Thread"
   it has a lower priority than the "Speedy_Thread" */

void  Slow_Thread_entry(ULONG thread_input)
{


ULONG current_time;

   while(1)
   {
      /* Activity 5 - 12 timer-ticks  *** critical section ***  */

      /* Get the mutex with suspension */
      tx_mutex_get(&my_mutex, TX_WAIT_FOREVER);

      tx_thread_sleep(12);

      /* Release the mutex  */
      tx_mutex_put(&my_mutex);

      /* Activity 6 - 8 timer-ticks  */
      tx_thread_sleep(8);

      /* Activity 7 - 11 timer-ticks  *** critical section ***  */

      /* Get the mutex with suspension  */
      tx_mutex_get(&my_mutex, TX_WAIT_FOREVER);

      tx_thread_sleep(11);

      /* Release the mutex  */
      tx_mutex_put(&my_mutex);

      /* Activity 8 - 9 timer-ticks  */
      tx_thread_sleep(9);

      current_time = tx_time_get();
      sprintf(buffer, "Current Time: %5lu  Slow_Thread finished a cycle...\n",
              current_time);
       putsUSART1(buffer);

    }
}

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

/* USER CODE END 1 */
