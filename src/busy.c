#include <FreeRTOS.h>
#include <pico/stdlib.h>
#include <stdio.h>
#include <task.h>
#include <pico/sync.h>
#include <semphr.h>
#include <pico/cyw43_arch.h>

SemaphoreHandle_t semaphore;


void busy_busy(__unused void *params) {
  for (int i = 0; ; i++);
}

void busy_yield(__unused void *params) {
  for (int i = 0; ; i++) {
    //taskYIELD();  Replace with appropriate function
  } 
}


void task_supervisor(__unused void *params) {
    // Keep just in case
    while (1) {}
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