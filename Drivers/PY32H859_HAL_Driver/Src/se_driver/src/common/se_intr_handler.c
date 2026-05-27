/**
 * @if copyright_display
 *      Copyright (C), 2018-2021, Arm Technology (China) Co., Ltd.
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

#if !defined(MBEDTLS_CONFIG_FILE)
#include "mbedtls/config.h"
#else
#include MBEDTLS_CONFIG_FILE
#endif

#if defined( SE_FOR_RUNTIME )

#include <stdint.h>
#include "se_regs.h"
#include "se_aca.h"
#include "se_sca.h"
#include "se_hash.h"
#include "se_trng.h"
#include "se_intr_handler.h"
#include "se_driver_internal.h"
#include "se_aca_internal.h"
#include "pal_log.h"
#include "se_event.h"

#define BIT_MASK( V, M ) ( ( V ) & ( M ) )

static void se_aca_intr_handler( void )
{
    volatile uint32_t value = 0;
    uint32_t tmp = 0;
    volatile uint32_t output_reg_val;

    value = DBH_READ_REGISTER( ACA, ACA_INTR_STAT );

    if ( BIT_MASK( value, DBH_ACA_FIFO_UNDER_WM_INTR ) ) {
        output_reg_val = DBH_READ_REGISTER( ACA, ACA_INTR_MASK );
        tmp = DBH_REG_FLD_GET(ACA_INTR_MASK,FIFO_UNDER_WM,output_reg_val);
        // PAL_LOG_ERR( "DBH_ACA_FIFO_UNDER_WM_INTR tmp:%x \n",tmp);
        if(tmp == 0){
            // PAL_LOG_ERR( "DBH_ACA_FIFO_UNDER_WM_INTR00 \n");
            DBH_REG_FLD_SET( ACA_INTR_MASK, FIFO_UNDER_WM, output_reg_val, 0x1 );
            DBH_WRITE_REGISTER( ACA, ACA_INTR_MASK, output_reg_val );
            se_release_event( DBH_EVENT_ACA_FIFO_READY );
        }
    }

    if ( BIT_MASK( value, DBH_ACA_ENGINE_DONE_INTR ) ) {
        output_reg_val = DBH_READ_REGISTER( ACA, ACA_INTR_MASK );
        tmp = DBH_REG_FLD_GET(ACA_INTR_MASK,ACA_DONE,output_reg_val);
        //  PAL_LOG_ERR( "DBH_ACA_ENGINE_DONE_INTR:%x\n",tmp);
        if(tmp == 0){
            // PAL_LOG_ERR( "DBH_ACA_FIFO_UNDER_WM_INTR \n");
            DBH_REG_FLD_SET( ACA_INTR_MASK, ACA_DONE, output_reg_val, 0x1 );
            DBH_WRITE_REGISTER( ACA, ACA_INTR_MASK, output_reg_val );
            se_release_event( DBH_EVENT_ACA_DONE );
        }
    }

    if ( BIT_MASK( value, DBH_ACA_CMD_FINISH_INTR ) ) {
        PAL_LOG_ERR( "value(%X) unexpect interupt DBH_ACA_CMD_FINISH_INTR!! \n",
                     value );
    }

    if ( BIT_MASK( value, DBH_ACA_FIFO_OVERFLOW_INTR ) ) {
        PAL_LOG_ERR( "value(%X) ACA process error unexpect interupt "
                     "DBH_ACA_FIFO_OVERFLOW_INTR \n",
                     value );
    }

    if ( BIT_MASK( value, DBH_ACA_DIV_ZERO_INTR ) ) {
        PAL_LOG_ERR( "value(%X) ACA process error unexpect interupt "
                     "DBH_ACA_DIV_ZERO_INTR \n",
                     value );
    }

    if ( BIT_MASK( value, DBH_ACA_MODINV_ZERO_INTR ) ) {
        PAL_LOG_ERR( "value(%X) ACA process error unexpect interupt "
                     "DBH_ACA_MODINV_ZERO_INTR \n",
                     value );
    }

    if ( BIT_MASK( value, DBH_ACA_MULT_RED_ERR_INTR ) ) {
        PAL_LOG_ERR( "value(%X) ACA process error unexpect interupt "
                     "DBH_ACA_MULT_RED_ERR_INTR \n",
                     value );
    }

    /*write clear the interrupt*/
    DBH_WRITE_REGISTER( ACA, ACA_INTR_STAT, value );
}

static uint32_t se_sca_intr_handler( void )
{
    volatile uint32_t value = 0;

    value = DBH_READ_REGISTER( SCA, SCA_INTR_STAT );

    if ( BIT_MASK( value, DBH_SCA_CMD_INTR ) ) {
        se_event_set_sca_status(0x00);
        se_release_event( DBH_EVENT_SCA_CMD_EXCUTED );
    }

    if ( BIT_MASK( value, DBH_SCA_INVAL_CMD_INTR ) ) {
        se_event_set_sca_status(DBH_SCA_INVALID_CMD_ERR);
        se_release_event( DBH_EVENT_SCA_CMD_EXCUTED );
        PAL_LOG_ERR( "value(%X) SCA process error unexpect interupt "
                     "DBH_SCA_INVAL_CMD_INTR \n",
                     value );
    }

    if ( BIT_MASK( value, DBH_SCA_INVAL_KEY_ERR_INTR ) ) {
        se_event_set_sca_status(DBH_SCA_KEY_TYPE_INVAL_ERR);
        se_release_event( DBH_EVENT_SCA_CMD_EXCUTED );
        PAL_LOG_ERR( "value(%X) SCA process error unexpect interupt "
                     "DBH_SCA_INVAL_KEY_ERR_INTR \n",
                     value );
    }

    if ( BIT_MASK( value, DBH_SCA_BUS_ERR_INTR ) ) {
        se_event_set_sca_status(DBH_SCA_BUS_ERR);
        se_release_event( DBH_EVENT_SCA_CMD_EXCUTED );
        PAL_LOG_ERR( "value(%X) SCA process error unexpect interupt "
                     "DBH_SCA_BUS_ERR_INTR \n",
                     value );
    }

    if ( BIT_MASK( value, DBH_SCA_WM_INTR ) ) {
        se_event_set_sca_status(DBH_SCA_INFO_WM);
        se_release_event( DBH_EVENT_SCA_CMD_EXCUTED );
        PAL_LOG_ERR(
            "value(%X) SCA process error unexpect interupt DBH_SCA_WM_INTR \n",
            value );
    }

    /*write clear the interrupt*/
    DBH_WRITE_REGISTER( SCA, SCA_INTR_STAT, value );

    return ( value );
}

static uint32_t se_hash_intr_handler( void )
{
    volatile uint32_t value = 0;

    value = DBH_READ_REGISTER( HASH, HASH_INTR_STAT );
    /* Watermark interrupt is ignored, so &0xF */

    if ( BIT_MASK( value, DBH_HASH_CMD_INTR ) ) {
        se_event_set_hash_status(0x00);
        se_release_event( DBH_EVENT_HASH_CMD_EXCUTED );
    }

    if ( BIT_MASK( value, DBH_HASH_INVALID_CMD_INTR ) ) {
        se_event_set_hash_status(DBH_HASH_INVALID_CMD_ERR);
        se_release_event( DBH_EVENT_HASH_CMD_EXCUTED );
        PAL_LOG_ERR( "value(%X) HASH process error unexpect interupt "
                     "DBH_HASH_INVALID_CMD_INTR \n",
                     value );
    }

    if ( BIT_MASK( value, DBH_HASH_PADDING_ERR_INTR ) ) {
        se_event_set_hash_status(DBH_HASH_PADDING_ERR);
        se_release_event( DBH_EVENT_HASH_CMD_EXCUTED );
        PAL_LOG_ERR( "value(%X) HASH process error unexpect interupt "
                     "DBH_HASH_PADDING_ERR_INTR \n",
                     value );
    }

    if ( BIT_MASK( value, DBH_HASH_BUS_ERR_INTR ) ) {
        se_event_set_hash_status(DBH_HASH_BUS_ERR);
        se_release_event( DBH_EVENT_HASH_CMD_EXCUTED );
        PAL_LOG_ERR( "value(%X) HASH process error unexpect interupt "
                     "DBH_HASH_BUS_ERR_INTR \n",
                     value );
    }

    if ( BIT_MASK( value, DBH_HASH_WM_INTR ) ) {
        se_event_set_hash_status(DBH_HASH_INFO_WM);
        se_release_event( DBH_EVENT_HASH_CMD_EXCUTED );
        PAL_LOG_ERR(
            "value(%X) HASH process error unexpect interupt DBH_HASH_WM_INTR \n",
            value );
    }
    /*write clear the interrupt*/
    DBH_WRITE_REGISTER( HASH, HASH_INTR_STAT, value );

    return ( value );
}

int se_intr_handler( void )
{
    volatile uint32_t value = 0;

    value = DBH_READ_REGISTER( TOP_STAT, TOP_INTR_STAT_HOST0 );
    value &= 0x7F;
    // PAL_LOG_ERR("se_intr_handler!\n" );

    if(BIT_MASK(value,DBH_STAT_ACA0_INTR)){
        se_aca_intr_handler( );
    }
    if(BIT_MASK(value,DBH_STAT_HASH0_INTR)){
        se_hash_intr_handler( );
    }
    if(BIT_MASK(value,DBH_STAT_SCA0_INTR)){
        se_sca_intr_handler( );
    }
    if(BIT_MASK(value,DBH_STAT_TRNG_INTR)){
        PAL_LOG_ERR( "!!!currently TRNG interrupt is not used !\n" );
    }

    return ( 0 );
}

//void SE_IRQHandler()
//{
//	se_intr_handler();
//}

int se_intr_sync_handler( se_event_type_t se_event )
{
    int ret;
    uint32_t status = 0;
    volatile uint32_t value = 0;

    value = DBH_READ_REGISTER( TOP_STAT, TOP_INTR_STAT_HOST0 );
    value &= 0x7F;
    switch ( se_event ) {
    case DBH_EVENT_SCA_CMD_EXCUTED:
        ret = se_sca_intr_handler( );
        if ( BIT_MASK( ret, DBH_SCA_INVAL_CMD_INTR ) ) {
            ret = DBH_SCA_INVALID_CMD_ERR;
            goto exit;
        } else if ( BIT_MASK( ret, DBH_SCA_INVAL_KEY_ERR_INTR ) ) {
            ret = DBH_SCA_KEYBITS_INVAL_ERR;
            goto exit;
        } else if ( BIT_MASK( ret, DBH_SCA_BUS_ERR_INTR ) ) {
            ret = DBH_SCA_BUS_ERR;
            goto exit;
        } else if ( BIT_MASK( ret, DBH_SCA_CMD_INTR ) ) {
            status = 1;
        } else {
            status = 0;
        }
        break;
    case DBH_EVENT_HASH_CMD_EXCUTED:
        ret = se_hash_intr_handler( );
        if ( BIT_MASK( ret, DBH_HASH_BUS_ERR_INTR ) ) {
            ret = DBH_HASH_BUS_ERR;
            goto exit;
        } else if ( BIT_MASK( ret, DBH_HASH_INVALID_CMD_INTR ) ) {
            ret = DBH_HASH_INVALID_CMD_ERR;
            goto exit;
        } else if ( BIT_MASK( ret, DBH_HASH_PADDING_ERR_INTR ) ) {
            ret = DBH_HASH_PADDING_ERR;
            goto exit;
        } else if ( BIT_MASK( ret, DBH_HASH_CMD_INTR ) ) {
            status = 1;
        } else {
            status = 0;
        }
        break;
    case DBH_EVENT_ACA_DONE:
        if ( DBH_STAT_ACA0_INTR == ( value & 0x01 ) ) {
            se_aca_intr_handler( );
            ACA_GET_ACA_DONE_STATUS( status );
        }
        break;
    case DBH_EVENT_ACA_FIFO_READY:
        if ( DBH_STAT_ACA0_INTR == ( value & 0x01 ) ) {
            se_aca_intr_handler( );
            ACA_GET_ACA_FIFO_READY_STATUS( status );
        }
        break;
    default:
        return ( -1 );
    }

    if ( status ) {
        ret = 0;
    } else {
        ret = -1;
    }
exit:
    return ( ret );
}
#endif /*SE_FOR_RUNTIME*/
/*************************** The End Of File*****************************/
