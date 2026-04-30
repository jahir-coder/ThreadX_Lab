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
#define 	sync_flags 		0xFFF
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN PV */
extern UART_HandleTypeDef huart1;

/* Define the ThreadX object control blocks */
TX_THREAD	Dispatcher_Thread;
TX_THREAD	Urgent_Thread;
TX_THREAD	Routine_Thread;

/*
   * To-do list 1
   * Define the ThreadX object control blocks for Important_Thread
   * */


/*
   * Define a TX_EVENT_FLAGS_GROUP control block called Synchronize
   * */
TX_EVENT_FLAGS_GROUP Synchronize;

/* Declare the application timer */
TX_TIMER        stats_timer;


ULONG actual_flags;
ULONG Urgent_thread_counter = 0, Routine_thread_counter = 0;
/*
   * To-do list 2
   * Declare and initialize the flag variable called Important_thread_counter with ULONG data type for Important_Thread;
   * and initialize it to 0.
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
VOID    Dispatcher_Thread_entry(ULONG thread_input);
VOID	Urgent_Thread_entry(ULONG thread_input);
VOID	Routine_Thread_entry(ULONG thread_input);
/*
   * To-do list 3
   * Define thread prototype for the Important Thread as other thread entry.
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
  CHAR* Urgent_stack_ptr;
  CHAR* Routine_stack_ptr;
  CHAR* Dispatcher_stack_ptr;
  CHAR* Important_stack_ptr;

  /* Allocate the stack for the Urgent_Thread.  */
  ret = tx_byte_allocate(byte_pool, (VOID**)&Urgent_stack_ptr,
      STACK_SIZE, TX_NO_WAIT);

  /* Create Urgent_Thread.  */
  if(ret == TX_SUCCESS)
  {
	  tx_thread_create(&Urgent_Thread, "Urgent_Thread",
			  Urgent_Thread_entry, 0, Urgent_stack_ptr, STACK_SIZE,
		 5, 5, TX_NO_TIME_SLICE, TX_AUTO_START);
  }

  /* Allocate the stack for the Routine_Thread.  */
  ret = tx_byte_allocate(byte_pool, (VOID**)&Routine_stack_ptr,
      STACK_SIZE, TX_NO_WAIT);

  /* Create Routine_Thread.  */
  if(ret == TX_SUCCESS)
  {
	  tx_thread_create(&Routine_Thread, "Routine_Thread",
		  Routine_Thread_entry, 1, Routine_stack_ptr,
      STACK_SIZE, 15, 15, TX_NO_TIME_SLICE, TX_AUTO_START);
  }

  /* Allocate the stack for the Dispatcher_Thread.  */
  ret = tx_byte_allocate(byte_pool, (VOID**)&Dispatcher_stack_ptr,
      STACK_SIZE, TX_NO_WAIT);

  /* Create Dispatcher_Thread.  */
  if(ret == TX_SUCCESS)
  {
	  tx_thread_create(&Dispatcher_Thread, "Dispatcher_Thread",
			  Dispatcher_Thread_entry, 1, Dispatcher_stack_ptr,
      STACK_SIZE, 2, 2, TX_NO_TIME_SLICE, TX_AUTO_START);
  }

  /*
     * To-do list 4
     * Allocate the stack for the Important_Thread.
     * */


  /*
     * To-do list 5
     * Create Important_Thread with priority  10, other parameters are similar to other threads.
     * */


  /*
     * To-do list 6
     * Create the event flags group used by all threads,
     * parameter 1: pointer to the event flags group Control Block is &Synchronize
     * parameter 2: name of the event flags group is "Synchronize"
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
/* Define the Dispatcher thread entry function */
void    Dispatcher_thread_entry(ULONG thread_input)
{
    /*  This is the Dispatcher thread - it has the highest priority and
        it periodically sets the event flags group to sync_flags. */
    while (1)
    {
        /* Sleep for 10 timer ticks and then set sync_flags using TX_OR.
           The other threads will suspend while waiting for sync_flags
           to appear in the event flags group */

        tx_thread_sleep(10);
        tx_event_flags_set(&Synchronize, sync_flags, TX_OR);
    }
}


/* Entry function definition of the "Urgent_Thread"
   it has a higher priority than the "Routine_Thread" */

void  Urgent_Thread_entry(ULONG thread_input)
{
    /* This is the Urgent thread - it has a priority of 5. */
   while (1)
   {
       /* Wait for sync_flags to appear in the event flags group
          using TX_AND_CLEAR, then sleep 5 timer ticks */

       tx_event_flags_get(&Synchronize, sync_flags, TX_AND_CLEAR,
           &actual_flags, TX_WAIT_FOREVER);

       /* Increment the thread counter */
       Urgent_thread_counter++;

       tx_thread_sleep(5);
   }
}

/****************************************************/

/* Entry function definition of the "Routine_Thread"
   it has a lower priority than the "Urgent_Thread" */

void  Routine_Thread_entry(ULONG thread_input)
{
    /* This is the Routine thread - it has a priority of 15. */
   while(1)
   {
       /* Wait for sync_flags to appear in the event flags group
          using TX_AND, then sleep 12 timer ticks */

       tx_event_flags_get(&Synchronize, sync_flags, TX_AND,
           &actual_flags, TX_WAIT_FOREVER);

       /* Increment the thread counter */
       Routine_thread_counter++;

       tx_thread_sleep(12);
    }
}

/*
   * To-do list 7
   * Entry function definition of the "Important_Thread", it has a lower priority than the "Urgent_Thread" ,
   * but higher priority than Routine thread.
   * */





/****************************************************/

/* Display statistics at periodic intervals */
void print_stats (ULONG invalue)
{
   ULONG   current_time, current_flags;
   /* Define variables for Routine thread performance info */
   ULONG   resumptions_Routine, suspensions_Routine;

   /* Define variables for Urgent thread performance info */
   ULONG   resumptions_Urgent, suspensions_Urgent;

   /* Define variables for Important thread performance info */
   ULONG   resumptions_Important, suspensions_Important;


   /* Retrieve performance information on Routine thread */
   tx_thread_performance_info_get(&Routine_Thread, &resumptions_Routine,
       &suspensions_Routine, TX_NULL, TX_NULL,
       TX_NULL, TX_NULL, TX_NULL, TX_NULL,
       TX_NULL, TX_NULL);

   /* Retrieve performance information on Urgent thread */
   tx_thread_performance_info_get(&Urgent_Thread, &resumptions_Urgent,
       &suspensions_Urgent, TX_NULL, TX_NULL,
       TX_NULL, TX_NULL, TX_NULL, TX_NULL,
       TX_NULL, TX_NULL);

   /* Retrieve performance information on Urgent thread */
   tx_thread_performance_info_get(&Important_Thread, &resumptions_Important,
       &suspensions_Important, TX_NULL, TX_NULL,
       TX_NULL, TX_NULL, TX_NULL, TX_NULL,
       TX_NULL, TX_NULL);


   current_time = tx_time_get();
   tx_event_flags_info_get(&Synchronize, TX_NULL,
       &current_flags, TX_NULL, TX_NULL, TX_NULL);


   sprintf(buffer, "\nProjectEventFlags: 3 threads, 1 byte pool, 1 event flags group, and 1 timer.\n\n");
    putsUSART1(buffer);

    sprintf(buffer, "Current Time:                    %lu\n", current_time);
    putsUSART1(buffer);
    sprintf(buffer, "  Routine thread resumptions:    %lu\n", resumptions_Routine);
    putsUSART1(buffer);
    sprintf(buffer, "  Routine thread suspensions:    %lu\n", suspensions_Routine);
    putsUSART1(buffer);
    sprintf(buffer, "      Routine_thread counter:    %lu\n\n", Routine_thread_counter);
    putsUSART1(buffer);


    sprintf(buffer, "Urgent thread resumptions:       %lu\n", resumptions_Urgent);
    putsUSART1(buffer);
    sprintf(buffer, "Urgent thread suspensions:       %lu\n", suspensions_Urgent);
    putsUSART1(buffer);
    sprintf(buffer, "    Urgent_thread counter:       %lu\n\n", Urgent_thread_counter);
    putsUSART1(buffer);

    sprintf(buffer, "Important thread resumptions:       %lu\n", resumptions_Important);
    putsUSART1(buffer);
    sprintf(buffer, "Important thread suspensions:       %lu\n", suspensions_Important);
    putsUSART1(buffer);
    sprintf(buffer, "    Important counter:       %lu\n\n", Important_thread_counter);
    putsUSART1(buffer);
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
