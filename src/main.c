#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

/* Define thread stack sizes */
#define THREAD1_STACK_SIZE 1024
#define THREAD2_STACK_SIZE 1024

/* Define thread priorities (lower number = higher priority) */
#define THREAD1_PRIORITY 7
#define THREAD2_PRIORITY 7

/* Thread execution counters */
static uint32_t thread1_count = 0;
static uint32_t thread2_count = 0;

/* Thread function prototypes */
void thread1_entry(void *, void *, void *);
void thread2_entry(void *, void *, void *);

/* Define thread stacks */
K_THREAD_STACK_DEFINE(thread1_stack, THREAD1_STACK_SIZE);
K_THREAD_STACK_DEFINE(thread2_stack, THREAD2_STACK_SIZE);

/* Define thread control blocks */
struct k_thread thread1_data;
struct k_thread thread2_data;

/* Thread IDs */
k_tid_t thread1_id;
k_tid_t thread2_id;

/**
 * Thread 1 Entry Point
 * Executes every 1 second
 */
void thread1_entry(void *p1, void *p2, void *p3)
{
    ARG_UNUSED(p1);
    ARG_UNUSED(p2);
    ARG_UNUSED(p3);

    printk("Thread 1: Started - Priority: %d\n", THREAD1_PRIORITY);

    while (1) {
        thread1_count++;
        printk("[Thread 1] Running - Execution count: %u - Time: %lld ms\n",
               thread1_count, k_uptime_get());
        
        /* Sleep for 1000 milliseconds (1 second) */
        k_sleep(K_MSEC(1000));
    }
}

/**
 * Thread 2 Entry Point
 * Executes every 2 seconds
 */
void thread2_entry(void *p1, void *p2, void *p3)
{
    ARG_UNUSED(p1);
    ARG_UNUSED(p2);
    ARG_UNUSED(p3);

    printk("Thread 2: Started - Priority: %d\n", THREAD2_PRIORITY);

    while (1) {
        thread2_count++;
        printk("[Thread 2] Running - Execution count: %u - Time: %lld ms\n",
               thread2_count, k_uptime_get());
        
        /* Sleep for 2000 milliseconds (2 seconds) */
        k_sleep(K_MSEC(2000));
    }
}

/**
 * Main Function
 * Creates and starts both threads
 */
int main(void)
{
    printk("\n=================================================\n");
    printk("Zephyr RTOS Multi-Threading Demo on RISC-V\n");
    printk("=================================================\n\n");

    /* Create Thread 1 */
    thread1_id = k_thread_create(&thread1_data, thread1_stack,
                                  K_THREAD_STACK_SIZEOF(thread1_stack),
                                  thread1_entry,
                                  NULL, NULL, NULL,
                                  THREAD1_PRIORITY, 0, K_NO_WAIT);
    k_thread_name_set(thread1_id, "thread_1");

    /* Create Thread 2 */
    thread2_id = k_thread_create(&thread2_data, thread2_stack,
                                  K_THREAD_STACK_SIZEOF(thread2_stack),
                                  thread2_entry,
                                  NULL, NULL, NULL,
                                  THREAD2_PRIORITY, 0, K_NO_WAIT);
    k_thread_name_set(thread2_id, "thread_2");

    printk("Main: Both threads created successfully\n");
    printk("Main: Scheduler will manage thread execution\n\n");

    /* Main thread continues but threads run independently */
    return 0;
}
