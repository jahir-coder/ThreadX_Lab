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

/*
   * To-do list 1
   * Define a TX_EVENT_FLAGS_GROUP control block called my_event_group
   * */


/* Declare the application timer */
TX_TIMER        stats_timer;

/* Declare the counters and accumulators */
ULONG           Speedy_Thread_counter = 0,
                total_speedy_time = 0;
ULONG           Slow_Thread_counter = 0,
                total_slow_time = 0;

/*
   * To-do list 2
   * Declare and initialize the following flag variables with ULONG data type
   * 1. speedy_flags: initialize to 0xF0
   * 2. slow_flags: initialize to 0x0F
   * 3. actual_flags
   * */


char buffer[1024];
uint8_t tracex_buffer[64000] __attribute__ ((section (".trace")));
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN PFP */
void putchUSART1 (char ch);
void putsUSART1 (char* ch);

/* Define prototype for Timer expiration function */
VOID    print_stats(ULONG);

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

  /* Create the event flags group used by both threads,
     initialize to slow_flags (0X0F).  */
  /*
     * To-do list 3
     * Create the event flags group used by both threads,
     * parameter 1: pointer to the event flags group Control Block is &my_event_group
     * parameter 2: name of the event flags group is "my_event_group"
     * */



  //speedy_thread will be the first thread to execute
  /*
     * To-do list 4
     * initialize/set the event flags group to slow_flags (0X0F).
     * parameter 1: pointer to the event flags group Control Block is &my_event_group
     * parameter 2: flags to be set is slow_flags
	 * parameter 3: set option is TX_OR
     * */



  /* Create and activate the timer */
  tx_timer_create (&stats_timer, "stats_timer", print_stats,
                   0x1234, 500, 500, TX_AUTO_ACTIVATE);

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
UINT ret;
ULONG current_time;
ULONG   start_time;

   while (1)
   {
	  /* Get the starting time for this cycle */
	  start_time = tx_time_get();

      /* Activity 1:  2 timer-ticks */
      tx_thread_sleep(2);

      /* Activity 2: Wait for slow_flags in the event flags group, set it
         to speedy_flags, and hold it for 5 timer-ticks. */
      ret = tx_event_flags_get(&my_event_group, slow_flags, TX_AND_CLEAR,
                                         &actual_flags, TX_WAIT_FOREVER);
      if (ret != TX_SUCCESS) break;   /* Check status.  */

      ret = tx_event_flags_set(&my_event_group, speedy_flags, TX_OR);
      if (ret != TX_SUCCESS) break;   /* Check status.  */

      tx_thread_sleep(5);

      /* Activity 3:  4 timer-ticks */
      tx_thread_sleep(4);

      /* Activity 4:  Wait for slow_flags in the event flags group, set it
         to speedy_flags, and hold it for 3 timer-ticks. */
      /*
		 * To-do list 5
		 * Call tx_event_flags_get() to wait on slow_flags from my_event_flag_group.
		 * parameter 1: pointer to the MCB of my_event_flag_group
		 * parameter 2: Requested flag is slow_flags
		 * parameter 3: get_option is TX_AND_CLEAR
		 * parameter 4: actual flags pointer is &actual_flags
		 * parameter 5: wait option is TX_WAIT_FOREVER
		 *
		 * The return value of this function call is assigned to the variable ret for checking.
		 * */



      if (ret != TX_SUCCESS) break;   /* Check status.  */

      /*
  		 * To-do list 6
  		 * Call tx_event_flags_set() to set speedy_flags in my_event_flag_group.
  		 * parameter 1: pointer to the MCB of my_event_flag_group
  		 * parameter 2: flags to be set is speedy_flags
  		 * parameter 3: set option is TX_OR
		 *
  		 * The return value of this function call is assigned to the variable ret for checking.
  		 * */
   

      if (ret != TX_SUCCESS) break;   /* Check status.  */

      tx_thread_sleep(3);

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
	UINT ret;
	ULONG current_time;
	ULONG   start_time;

   while(1)
   {
		  /* Get the starting time for this cycle */
		  start_time = tx_time_get();

	      /* Activity 5 - Wait for speedy_flags in the event flags group, set it
	         to slow_flags, and hold it for 12 timer-ticks.  */
	  ret = tx_event_flags_get(&my_event_group, speedy_flags, TX_AND_CLEAR,
	                                   &actual_flags, TX_WAIT_FOREVER);
      if (ret != TX_SUCCESS) break;   /* Check status.  */

      ret = tx_event_flags_set(&my_event_group, slow_flags, TX_OR);
      if (ret != TX_SUCCESS) break;   /* Check status.  */

      tx_thread_sleep(12);

      /* Activity 6 - 8 timer-ticks  */
      tx_thread_sleep(8);

      /* Activity 7 - 11 timer-ticks   */

      /* Activity 7:  Wait for speedy_flags in the event flags group, set it
          to slow_flags, and hold it for 11 timer-ticks.  */
      /*
		 * To-do list 7
		 * Call tx_event_flags_get() to on speedy_flags from my_event_flag_group.
		 * parameter 1: pointer to the MCB of my_event_flag_group
		 * parameter 2: Requested flag is speedy_flags
		 * parameter 3: get_option is TX_AND_CLEAR
		 * parameter 4: actual flags pointer is &actual_flags
		 * parameter 5: wait option is TX_WAIT_FOREVER
		 *
		 * The return value of this function call is assigned to the variable ret for checking.
		 * */


      if (ret != TX_SUCCESS) break;   /* Check status.  */
      /*
  		 * To-do list 8
  		 * Call tx_event_flags_set() to set slow_flags in my_event_flag_group.
  		 * parameter 1: pointer to the MCB of my_event_flag_group
  		 * parameter 2: flags to be set is slow_flags
  		 * parameter 3: set option is TX_OR
		 *
  		 * The return value of this function call is assigned to the variable ret for checking.
  		 * */


      if (ret != TX_SUCCESS) break;   /* Check status.  */

      tx_thread_sleep(11);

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
