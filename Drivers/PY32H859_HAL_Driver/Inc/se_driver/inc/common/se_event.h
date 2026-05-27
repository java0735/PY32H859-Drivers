/**
 * @if copyright_display
 *      Copyright (C), 2018-2018, Arm Technology (China) Co., Ltd.
 *      All rights reserved
 *
 *      The content of this file or document is CONFIDENTIAL and PROPRIETARY
 *      to Arm Technology (China) Co., Ltd. It is subject to the terms of a
 *      License Agreement between Licensee and Arm Technology (China) Co., Ltd
 *      restricting among other things, the use, reproduction, distribution
 *      and transfer.  Each of the embodiments, including this information and
 *      any derivative work shall retain this copyright notice.
 * @endif
 */

#ifndef __SE_EVENT_H__
#define __SE_EVENT_H__

#include "pal.h"

typedef enum _se_event_type_t {
    DBH_EVENT_SCA_CMD_EXCUTED = 0,
    DBH_EVENT_HASH_CMD_EXCUTED,
    DBH_EVENT_ACA_DONE,
    DBH_EVENT_ACA_FIFO_READY,
} se_event_type_t;

typedef enum _se_mutex_type_t {
    DBH_SCA_MUTEX = 0,
    DBH_HASH_MUTEX,
    DBH_ACA_MUTEX,
    DBH_TRNG_MUTEX,
    DBH_OTP_MUTEX,
} se_mutex_type_t;

int32_t se_event_init( void );
void se_event_cleanup( void );
#if defined(SE_FOR_RUNTIME)
int32_t se_wait_event( se_event_type_t se_event );
int32_t se_release_event( se_event_type_t se_event );
void se_event_set_sca_status(int32_t status);
void se_event_set_hash_status(int32_t status);
#endif
int32_t se_mutex_lock( se_mutex_type_t se_mutex );
int32_t se_mutex_unlock( se_mutex_type_t se_mutex );

#endif
/*************************** The End Of File*****************************/
