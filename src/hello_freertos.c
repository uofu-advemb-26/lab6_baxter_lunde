#include <FreeRTOS.h>
#include <pico/stdlib.h>
#include <stdio.h>
#include <task.h>
#include <pico/sync.h>
#include <semphr.h>
#include <pico/cyw43_arch.h>

SemaphoreHandle_t semaphore;


void task_1(__unused void *params) {
  printf("High priority task entered.\n");
  vTaskDelay(1000);
    
  if (xSemaphoreTake(semaphore, (TickType_t)10) == pdTRUE)
  {
    printf("High priority task got the semaphore.\n");
    vTaskDelay(1000 / portTICK_PERIOD_MS);
    xSemaphoreGive(semaphore);
    printf("High priority gave back semaphore.\n");
  }
  else
  {
    printf("High priority task did not get the semaphore.\n");
  }

  while (1)
  {
    vTaskDelay(1 / portTICK_PERIOD_MS);
  }
}

void task_2(__unused void *params) {
  printf("Medium priority task entered.\n");
  while (1)
  {
  }
}


void task_3(__unused void *params) {
  printf("Low priority task entered.\n");
  if (xSemaphoreTake(semaphore, (TickType_t)10) == pdTRUE)
  {
    printf("Low priority task got the semaphore.\n");
    vTaskDelay(1000 / portTICK_PERIOD_MS);
    xSemaphoreGive(semaphore);
    printf("Low priority gave back semaphore.\n");
  }
  else
  {
    printf("Low priority task did not get the semaphore.\n");
  }

  while (1)
  {
    vTaskDelay(1 / portTICK_PERIOD_MS);
  }

}

void task_supervisor(__unused void *params) {

    TaskHandle_t task_1_handle, task_2_handle, task_3_handle;

    xTaskCreate(task_1, "Task1", configMINIMAL_STACK_SIZE, NULL,
              tskIDLE_PRIORITY + 2UL, &task_1_handle);

    xTaskCreate(task_2, "Task2", configMINIMAL_STACK_SIZE, NULL,
              tskIDLE_PRIORITY + 1UL, &task_2_handle);

    xTaskCreate(task_3, "Task3", configMINIMAL_STACK_SIZE, NULL,
              tskIDLE_PRIORITY, &task_3_handle);
    
    vTaskDelay(500);
    while (1)
    {
    }
}


int main(void) {
  stdio_init_all();
  hard_assert(cyw43_arch_init() == PICO_OK);
  sleep_ms(10000); // Give time for TTY to attach.

  semaphore = xSemaphoreCreateBinary();

  const char *rtos_name;
  rtos_name = "FreeRTOS";
  TaskHandle_t task;
  xTaskCreate( task_supervisor, "Supervisor_thread",
              configMINIMAL_STACK_SIZE, NULL, tskIDLE_PRIORITY + 4UL, &task);

  vTaskStartScheduler();
  return 0;
}