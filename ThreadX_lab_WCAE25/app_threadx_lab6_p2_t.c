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

#define     NUMBER_OF_MESSAGES 100
#define     MESSAGE_SIZE       TX_1_ULONG
#define     QUEUE_SIZE         NUMBER_OF_MESSAGES * MESSAGE_SIZE * sizeof(ULONG)

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */
extern UART_HandleTypeDef huart1;
/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN PV */
/* Define the ThreadX object control blocks */
TX_THREAD	Dispatcher_Thread;
TX_THREAD	Urgent_Thread;
TX_THREAD	Routine_Thread;

/*
   * To-do list 1
   * Define the ThreadX object control blocks for Important_Thread
   * */



TX_QUEUE      UrgentQueue, RoutineQueue;
/*
   * To-do list 2
   * Define the Message Queue object control block for Important_Thread
   * Similar to UrgentQueue and RoutineQueue
   * */



/* Declare the application timer */
TX_TIMER        stats_timer;


ULONG  Dispatcher_counter = 0, Urgent_counter = 0, Routine_counter = 0;
ULONG  DispatcherMessage = 0, UrgentMessage, RoutineMessage, ImportantMessage;


ULONG Important_counter = 0;

char buffer[1024];
uint8_t tracex_buffer[64000] __attribute__ ((section (".trace")));
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN PFP */
void putchUSART1 (char ch);
void putsUSART1 (char* ch);
/* Define thread prototypes.  */
void    Dispatcher_entry(ULONG thread_input);
void    Urgent_entry(ULONG thread_input);
void    Routine_entry(ULONG thread_input);
void    print_stats(ULONG);

/*
   * To-do list 3
   * Define thread prototype for Important_Thread
   * Similar to Urgent_entry and Routine_entry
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

  CHAR* UrgentQueue_ptr;
  CHAR* RoutineQueue_ptr;
  CHAR* ImportantQueue_ptr;

  /* Allocate the stack for the Urgent_Thread.  */
  ret = tx_byte_allocate(byte_pool, (VOID**)&Urgent_stack_ptr,
      STACK_SIZE, TX_NO_WAIT);

  /* Create Urgent_Thread.  */
  if(ret == TX_SUCCESS)
  {
	  tx_thread_create(&Urgent_Thread, "Urgent_Thread",
			  Urgent_entry, 0, Urgent_stack_ptr, STACK_SIZE,
		 5, 5, TX_NO_TIME_SLICE, TX_AUTO_START);
  }

  /* Allocate the stack for the Routine_Thread.  */
  ret = tx_byte_allocate(byte_pool, (VOID**)&Routine_stack_ptr,
      STACK_SIZE, TX_NO_WAIT);

  /* Create Routine_Thread.  */
  if(ret == TX_SUCCESS)
  {
	  tx_thread_create(&Routine_Thread, "Routine_Thread",
		  Routine_entry, 1, Routine_stack_ptr,
      STACK_SIZE, 15, 15, TX_NO_TIME_SLICE, TX_AUTO_START);
  }

  /* Allocate the stack for the Dispatcher_Thread.  */
  ret = tx_byte_allocate(byte_pool, (VOID**)&Dispatcher_stack_ptr,
      STACK_SIZE, TX_NO_WAIT);

  /* Create Dispatcher_Thread.  */
  if(ret == TX_SUCCESS)
  {
	  tx_thread_create(&Dispatcher_Thread, "Dispatcher_Thread",
			  Dispatcher_entry, 1, Dispatcher_stack_ptr,
      STACK_SIZE, 2, 2, TX_NO_TIME_SLICE, TX_AUTO_START);
  }

  /*
     * To-do list 4
     * Allocate the stack for the Important_Thread
     * */


  /*
     * To-do list 5
     * Create Important_Thread with priority  10, other parameters are similar to other threads.
     * */
 


  /* Create the Urgent queue */
  tx_byte_allocate(byte_pool, (VOID**)&UrgentQueue_ptr, QUEUE_SIZE,
      TX_NO_WAIT);
  tx_queue_create(&UrgentQueue, "UrgentQueue", MESSAGE_SIZE, UrgentQueue_ptr,
      QUEUE_SIZE);

  /* Create the Routine queue */
  tx_byte_allocate(byte_pool, (VOID**)&RoutineQueue_ptr, QUEUE_SIZE,
      TX_NO_WAIT);
  tx_queue_create(&RoutineQueue, "RoutineQueue", MESSAGE_SIZE,
      RoutineQueue_ptr, QUEUE_SIZE);

 
  tx_byte_allocate(byte_pool, (VOID**)&ImportantQueue_ptr, QUEUE_SIZE,
      TX_NO_WAIT);
  tx_queue_create(&ImportantQueue, "ImportantQueue", MESSAGE_SIZE,
      ImportantQueue_ptr, QUEUE_SIZE);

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
/* Entry function definition of Dispatcher
   it has a higher priority than the other threads and
   it sends messages to the queues */

void    Dispatcher_entry(ULONG thread_input)
{
    while (1)
    {
        /* Send messages to UrgentQueue and RoutineQueue with sleep intervals */

        Dispatcher_counter++;

        DispatcherMessage++;
        tx_queue_send(&UrgentQueue, &DispatcherMessage, TX_WAIT_FOREVER);
        tx_thread_sleep(10);

        DispatcherMessage++;
        tx_queue_send(&RoutineQueue, &DispatcherMessage, TX_WAIT_FOREVER);
        tx_thread_sleep(5);

	/*
           * To-do list 6
           * Send data to the ImportantQueue in the same way
           * */
    }
}

/************************************************************/
/* Entry function definition of Urgent
   It has a lower priority than Dispatcher and it receives
   messages from UrgentQueue */

void    Urgent_entry(ULONG thread_input)
{
    while (1)
    {
        /* Receive a message from UrgentQueue and sleep 3 timer ticks.  */
        tx_queue_receive(&UrgentQueue, &UrgentMessage, TX_WAIT_FOREVER);
        Urgent_counter++;
        tx_thread_sleep(3);
    }
}

/************************************************************/
/* Entry function definition of Routine
   It has a lower priority than Dispatcher and it receives
   messages from RoutineQueue */

void    Routine_entry(ULONG thread_input)
{
    while (1)
    {
        /* Receive a message from RoutineQueue and sleep 17 timer ticks.  */
        tx_queue_receive(&RoutineQueue, &RoutineMessage, TX_WAIT_FOREVER);
        Routine_counter++;
        tx_thread_sleep(17);
    }
}

/*
   * To-do list 7
   * Entry function definition of Important
   * It has a lower priority than Dispatcher and it receives messages from ImportantQueue
   * */





/* Display statistics at periodic intervals */
void print_stats (ULONG invalue)
{
    ULONG   current_time, UrgentEnqueued, RoutineEnqueued, ImportantEnqueued;
    current_time = tx_time_get();
    tx_queue_info_get(&UrgentQueue, TX_NULL, &UrgentEnqueued, TX_NULL, TX_NULL, TX_NULL, TX_NULL);
    tx_queue_info_get(&RoutineQueue, TX_NULL, &RoutineEnqueued, TX_NULL, TX_NULL, TX_NULL, TX_NULL);
    tx_queue_info_get(&ImportantQueue, TX_NULL, &ImportantEnqueued, TX_NULL, TX_NULL, TX_NULL, TX_NULL);


   sprintf(buffer, "\nProjectEventFlags: 3 threads, 1 byte pool, 2 message queues, and 1 timer.\n\n");
    putsUSART1(buffer);

    sprintf(buffer, "Current Time:                    %lu\n", current_time);
    putsUSART1(buffer);
    sprintf(buffer, "      Dispatcher_thread counter:    %lu\n\n", Dispatcher_counter);
    putsUSART1(buffer);
    sprintf(buffer, "      Routine_thread counter:    %lu\n\n", Routine_counter);
    putsUSART1(buffer);
    sprintf(buffer, "    Urgent_thread counter:       %lu\n\n", Urgent_counter);
    putsUSART1(buffer);
    sprintf(buffer, "    Important counter:       %lu\n\n", Important_counter);
    putsUSART1(buffer);
    sprintf(buffer, "          last message # sent:       %lu\n", DispatcherMessage);

    sprintf(buffer, "        Urgent message # recd:       %lu\n", UrgentMessage);
    putsUSART1(buffer);
    sprintf(buffer, "         UrgentQueue contents:       %lu\n", UrgentEnqueued);
    putsUSART1(buffer);
    sprintf(buffer, "       Routine message # recd:       %lu\n", RoutineMessage);
    putsUSART1(buffer);
    sprintf(buffer, "        RoutineQueue contents:       %lu\n\n", RoutineEnqueued);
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
