#include "pal_semaphore.h"
#include "main.h"
//#include "pal_log.h"
//#include "semphr.h"
//#include "FreeRTOS.h"
//#include "semphore.h"

void pal_sema_init( semaphore_t *sem, int val )
{
    (void) sem;
    (void) val;
    return;
}

void pal_sema_down( semaphore_t sem )
{
    (void) sem;
    HAL_Delay(5);
    return;
}

void pal_sema_up( semaphore_t sem )
{
    (void) sem;
}

void pal_sema_destroy( semaphore_t sem )
{
    (void) sem;
}
