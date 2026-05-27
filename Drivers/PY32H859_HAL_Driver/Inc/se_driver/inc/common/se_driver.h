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

#ifndef __SE_DRIVER_H__
#define __SE_DRIVER_H__

#include <stdbool.h>

typedef enum se_module_type {
    DBH_MODULE_HASH = 0,
    DBH_MODULE_SCA,
    DBH_MODULE_ACA,
    DBH_MODULE_OTP,
    DBH_MODULE_TRNG,
    DBH_MODULE_INVLID,
} se_module_type_t;

/**
 * \brief          This function enable the se sub module clock.
 *
 * \param type     Se sub module type.
 *
 * \return         \c 0 on success, -1 on failure.
 */

int se_clk_enable( se_module_type_t type );

/**
 * \brief          This function disable the se sub module clock.
 *
 * \param type     Se sub module type.
 *
 * \return         \c 0 on success, -1 on failure.
 */

int se_clk_disable( se_module_type_t type );

/**
 * \brief               This function init se driver.
 *
 * \param dbh_base_addr Se system address.
 *
 * \return         \c 0 on success, -1 on failure.
 */
int se_driver_init( uint32_t dbh_base_addr );
/**
 * \brief               This function cleanup se driver.
 *
 */
void se_driver_cleanup( void );

#endif /* __SE_DRIVER_H__ */
