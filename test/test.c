#include <stdio.h>
#include <pico/stdlib.h>
#include <stdint.h>
#include <unity.h>
#include "unity_config.h"

#include <FreeRTOS.h>
#include "task.h"
#include <pico/time.h>

#include "compeating_threads.h"


#define LOW_PRIORITY ( tskIDLE_PRIORITY + 1UL )
#define HIGH_PRIORITY ( tskIDLE_PRIORITY + 2UL )
#define SUPERVISOR_PRIORITY ( tskIDLE_PRIORITY + 3UL )


void setUp(void) {}

void tearDown(void) {}

void start_thread_test(TaskFunction_t t1_func, TaskFunction_t t2_func, uint64_t *t1_time, uint64_t *t2_time, uint64_t t1_t2_delay_ms, BaseType_t t1_priority, BaseType_t t2_priority) {
    TaskHandle_t t1, t2;

    TickType_t start_ticks = xTaskGetTickCount();
    uint64_t start_count = portGET_RUN_TIME_COUNTER_VALUE();

    xTaskCreate(t1_func, "t1", configMINIMAL_STACK_SIZE, NULL, t1_priority, &t1);

    vTaskDelay(t1_t2_delay_ms / portTICK_PERIOD_MS);

    xTaskCreate(t2_func, "t2", configMINIMAL_STACK_SIZE, NULL, t2_priority, &t2);

    vTaskDelay(1000 / portTICK_PERIOD_MS);

    TaskStatus_t t1_status, t2_status;

    vTaskGetInfo(t1, &t1_status, pdTRUE, eInvalid);
    vTaskGetInfo(t2, &t2_status, pdTRUE, eInvalid);

    *t1_time = ulTaskGetRunTimeCounter(t1);
    *t2_time = ulTaskGetRunTimeCounter(t2);
    
    printf("Task 1 Runtime: %llu\n", *t1_time);
    printf("Task 2 Runtime: %llu\n", *t2_time);

    vTaskDelete(t1);
    vTaskDelete(t2);
}

void both_run_busy_same_priority(void) {
    uint64_t t1_time = 0, t2_time = 0;
    start_thread_test(busy_busy, busy_busy, &t1_time, &t2_time, 0, LOW_PRIORITY, LOW_PRIORITY);

    // Check that both tasks ran for approximately the same amount of time
    TEST_ASSERT(t1_time > 400000 && t1_time < 600000);
    TEST_ASSERT(t2_time > 400000 && t2_time < 600000);
}

void both_run_yield_same_priority(void) {
    uint64_t t1_time = 0, t2_time = 0;
    start_thread_test(busy_yield, busy_yield, &t1_time, &t2_time, 0, LOW_PRIORITY, LOW_PRIORITY);

    // Check that both tasks ran for approximately the same amount of time
    TEST_ASSERT(t1_time > 400000 && t1_time < 600000);
    TEST_ASSERT(t2_time > 400000 && t2_time < 600000);
}

void one_busy_one_yield_same_priority(void) {
    uint64_t t1_time = 0, t2_time = 0;
    start_thread_test(busy_busy, busy_yield, &t1_time, &t2_time, 0, LOW_PRIORITY, LOW_PRIORITY);

    // Check that both tasks ran for approximately the same amount of time
    TEST_ASSERT(t1_time > 900000);
    TEST_ASSERT(t2_time < 100000);
}

void both_run_busy_diff_priority_highest_first(void) {
    uint64_t t1_time = 0, t2_time = 0;
    start_thread_test(busy_busy, busy_busy, &t1_time, &t2_time, 0, HIGH_PRIORITY, LOW_PRIORITY);

    // Check that both tasks ran for approximately the same amount of time
    TEST_ASSERT(t1_time > 900000);
    TEST_ASSERT(t2_time == 0);
}

void both_run_busy_diff_priority_lowest_first(void) {
    uint64_t t1_time = 0, t2_time = 0;
    start_thread_test(busy_yield, busy_yield, &t1_time, &t2_time, 0, LOW_PRIORITY, HIGH_PRIORITY);

    // Check that both tasks ran for approximately the same amount of time
    TEST_ASSERT(t1_time < 100000);
    TEST_ASSERT(t2_time > 900000);
}

void both_run_yield_diff_priority_highest_first(void) {
    uint64_t t1_time = 0, t2_time = 0;
    start_thread_test(busy_yield, busy_yield, &t1_time, &t2_time, 0, HIGH_PRIORITY, LOW_PRIORITY);

    // Check that both tasks ran for approximately the same amount of time
    TEST_ASSERT(t1_time > 900000);
    TEST_ASSERT(t2_time == 0);
}

void both_run_yield_diff_priority_lowest_first(void) {
    uint64_t t1_time = 0, t2_time = 0;
    start_thread_test(busy_busy, busy_busy, &t1_time, &t2_time, 0, LOW_PRIORITY, HIGH_PRIORITY);

    // Check that both tasks ran for approximately the same amount of time
    TEST_ASSERT(t1_time < 100000);
    TEST_ASSERT(t2_time > 900000);
}

void test_supervisor(__unused void *params) {   
    while(1) {
        sleep_ms(5000); // Give time for TTY to attach.
        printf("Start tests\n");
        UNITY_BEGIN(); 
        RUN_TEST(both_run_busy_same_priority);
        RUN_TEST(both_run_yield_same_priority);
        RUN_TEST(one_busy_one_yield_same_priority);
        RUN_TEST(both_run_busy_diff_priority_highest_first);
        RUN_TEST(both_run_busy_diff_priority_lowest_first);
        RUN_TEST(both_run_yield_diff_priority_lowest_first);
        RUN_TEST(both_run_yield_diff_priority_highest_first);
        UNITY_END();
    }
}

int main (void)
{
    stdio_init_all();
    xTaskCreate(test_supervisor, "supervisor", configMINIMAL_STACK_SIZE, NULL, SUPERVISOR_PRIORITY, NULL);
    vTaskStartScheduler();
    
    return 0;
}
