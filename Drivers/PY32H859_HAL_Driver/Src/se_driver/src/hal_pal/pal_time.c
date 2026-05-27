#if defined( TEE_M )
#include "psa_sp_api.h"
#include "py32h8xx_hal.h"
#else
//#include "hal_platform.h"
#endif

#include "pal_time.h"

void pal_msleep( uint32_t msecs )
{
  (void)msecs;
#if defined( TEE_M )
    // psa_msleep( msecs );
    //HAL_Delay(msecs);
#else
//    hal_mdelay(msecs);
#endif
}

void pal_udelay( uint32_t usecs )
{
  (void)usecs;
#if defined( TEE_M )
    // psa_udelay( usecs );
    //HAL_Delay(usecs);
#else
//    hal_udelay(usecs);
#endif
}
