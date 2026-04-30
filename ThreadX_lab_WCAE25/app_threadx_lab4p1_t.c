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
TX_THREAD	Speedy_Thread;
TX_THREAD	Slow_Thread;

/* Define the semaphore object control blocks */
TX_SEMAPHORE	my_semaphore;

/* Declare the application timer */
/* To-do list 1: Define One Timer object control blocks called stats_timer
 * */


/* Declare the counters and accumulators */
/* To-do list 2:
 * Declare 4 variables with ULONG type and initialize them with 0;
 * Variable name 1: Speedy_Thread_counter
 * Variable name 2: total_speedy_time
 * Variable name 3: Slow_Thread_counter
 * Variable name 4: total_slow_time
 * */
ULONG           Speedy_Thread_counter = 0,
                total_speedy_time = 0;
ULONG           Slow_Thread_counter = 0,
                total_slow_time = 0;


char buffer[1024];
uint8_t tracex_buffer[64000] __attribute__ ((section (".trace")));
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN PFP */
void putchUSART1 (char ch);
void putsUSART1 (char* ch);

/* Define prototype for Timer expiration function */
/* To-do list 3: Define prototype for Timer expiration function
 *  One input parameter type is ULONG
 *  Return type is VOID
 *  function name is print_stats
 * */



/* Define thread prototypes.  */
VOID    Speedy_Thread_entry(ULONG thread_input);
VOID	Slow_Thread_entry(ULONG thread_input);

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
	  tx_thread_create(&Speedy_Thread, "Speedy_Thread",
			  Speedy_Thread_entry, 0, Speedy_stack_ptr, STACK_SIZE,
		 5, 5, TX_NO_TIME_SLICE, TX_AUTO_START);
  }

  /* Allocate the stack for the Slow_Thread.  */
  ret = tx_byte_allocate(byte_pool, (VOID**)&Slow_stack_ptr,
      STACK_SIZE, TX_NO_WAIT);

  /* Create Slow_Thread.  */
  if(ret == TX_SUCCESS)
  {
	  tx_thread_create(&Slow_Thread, "Slow_Thread",
		  Slow_Thread_entry, 1, Slow_stack_ptr,
      STACK_SIZE, 15, 15, TX_NO_TIME_SLICE, TX_AUTO_START);
  }

  /*
     * To-do list 4
     * Create the binary semaphore used by both threads
     * parameter 1: pointer to the Semaphore Control Block is &my_semaphore
     * parameter 2: Semaphore name is "my_semaphore"
     * parameter 3: Initial count of the semaphore is 1
     * */



  /*
   * To-do list 5
   * Create and activate an application timer
   * parameter 1: pointer to the Application Timer Control Block is &stats_timer
   * parameter 2: application timer name is "stats_timer"
   * parameter 3: Expiration function to call when the timer expires is print_stats
   * parameter 4: Input to pass to the Expiration Function is 0x1234
   * parameter 5: Initial number of timer-ticks is 500
   * parameter 6: Number of timer-clicks for all timer expirations after the first is 500
   * parameter 7: Auto activate option - TX_AUTO_ACTIVATE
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
ULONG   start_time;

   while (1)
   {
	  /* Get the starting time for this cycle */
	  start_time = tx_time_get();

      /* Activity 1:  2 timer-ticks */
      tx_thread_sleep(2);

      /*
		 * To-do list 6
		 * Call tx_semaphore_get() to get an instance of the binary semaphore with FOREVER suspension.
		 * 1st parameter - pointer to the MCB of my_semaphore
		 * 2nd parameter - TX_WAIT_FOREVER - suspend forever until a semaphore instance is available
		 * */



      /* Activity 2:  5 timer-ticks  *** critical section *** */
      tx_thread_sleep(5);

      /* Place an instance in the binary semaphore. */
      /*
		 * To-do list 7
		 * Call tx_semaphore_put() to place an instance of the binary semaphore.
		 * 1st parameter - pointer to the MCB of my_semaphore
		 * */



      /* Activity 3:  4 timer-ticks */
      tx_thread_sleep(4);

      /* Get an instance of the binary semaphore with suspension. */
      tx_semaphore_get(&my_semaphore, TX_WAIT_FOREVER);

      /* Activity 4:  3 timer-ticks  *** critical section *** */
      tx_thread_sleep(3);

      /* Place an instance in the binary semaphore. */
      tx_semaphore_put(&my_semaphore);

      /* Increment thread counter, compute cycle time & total time */
      Speedy_Thread_counter++;
      current_time = tx_time_get();
      total_speedy_time += current_time - start_time;

   }
}

/****************************************************/

/* Entry function definition of the "Slow_Thread"
   it has a lower priority than the "Speedy_Thread" */

void  Slow_Thread_entry(ULONG thread_input)
{

ULONG current_time;
ULONG   start_time;

   while(1)
   {
		  /* Get the starting time for this cycle */
		  start_time = tx_time_get();

      /* Activity 5 - 12 timer-ticks  *** critical section ***  */

	  /* Get an instance of the binary semaphore with suspension. */
	  tx_semaphore_get(&my_semaphore, TX_WAIT_FOREVER);

      tx_thread_sleep(12);

      /* Place an instance in the binary semaphore. */
      tx_semaphore_put(&my_semaphore);

      /* Activity 6 - 8 timer-ticks  */
      tx_thread_sleep(8);

      /* Activity 7 - 11 timer-ticks  *** critical section ***  */

	  /* Get an instance of the binary semaphore with suspension. */
	  tx_semaphore_get(&my_semaphore, TX_WAIT_FOREVER);

      tx_thread_sleep(11);

      /* Place an instance in the binary semaphore. */
      tx_semaphore_put(&my_semaphore);

      /* Activity 8 - 9 timer-ticks  */
      tx_thread_sleep(9);

      /* Increment thread counter, compute cycle time & total time */
      Slow_Thread_counter++;
      current_time = tx_time_get();
      total_slow_time += current_time - start_time;

    }
}

/****************************************************/

/* Display statistics at periodic intervals */
void print_stats (ULONG invalue)
{
   ULONG   current_time, avg_slow_time, avg_speedy_time;

   if ((Speedy_Thread_counter > 0) && (Slow_Thread_counter > 0))
   {
      current_time = tx_time_get();
      avg_slow_time = total_slow_time / Slow_Thread_counter;
      avg_speedy_time = total_speedy_time / Speedy_Thread_counter;

      sprintf(buffer, "\r\n**** Timing Info Summary\r\n\n");
      putsUSART1(buffer);

      sprintf(buffer, "\r\nCurrent Time:               %lu\r\n", current_time);
      putsUSART1(buffer);

      sprintf(buffer, "\r\nSpeedy_Thread counter:  %lu\r\n", Speedy_Thread_counter);
      putsUSART1(buffer);

      sprintf(buffer, "\r\nSpeedy_Thread avg time:  %lu\r\n", avg_speedy_time);
      putsUSART1(buffer);

      sprintf(buffer, "\r\n    Slow_Thread counter:  %lu\r\n", Slow_Thread_counter);
      putsUSART1(buffer);

      sprintf(buffer, "\r\n   Slow_Thread avg time:  %lu\r\n", avg_slow_time);
      putsUSART1(buffer);
   }
   else {
	   sprintf(buffer, "\r\nBypassing print_stats, Time: %lu\r\n", tx_time_get());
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
