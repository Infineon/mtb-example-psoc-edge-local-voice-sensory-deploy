/******************************************************************************
* File Name : inferencing_interface.c
*
* Description :
* Source file for Inference processing on CM55.
********************************************************************************
* (c) 2025-2026, Infineon Technologies AG, or an affiliate of Infineon
* Technologies AG. All rights reserved.
* This software, associated documentation and materials ("Software") is
* owned by Infineon Technologies AG or one of its affiliates ("Infineon")
* and is protected by and subject to worldwide patent protection, worldwide
* copyright laws, and international treaty provisions. Therefore, you may use
* this Software only as provided in the license agreement accompanying the
* software package from which you obtained this Software. If no license
* agreement applies, then any use, reproduction, modification, translation, or
* compilation of this Software is prohibited without the express written
* permission of Infineon.
*
* Disclaimer: UNLESS OTHERWISE EXPRESSLY AGREED WITH INFINEON, THIS SOFTWARE
* IS PROVIDED AS-IS, WITH NO WARRANTY OF ANY KIND, EXPRESS OR IMPLIED,
* INCLUDING, BUT NOT LIMITED TO, ALL WARRANTIES OF NON-INFRINGEMENT OF
* THIRD-PARTY RIGHTS AND IMPLIED WARRANTIES SUCH AS WARRANTIES OF FITNESS FOR A
* SPECIFIC USE/PURPOSE OR MERCHANTABILITY.
* Infineon reserves the right to make changes to the Software without notice.
* You are responsible for properly designing, programming, and testing the
* functionality and safety of your intended application of the Software, as
* well as complying with any legal requirements related to its use. Infineon
* does not guarantee that the Software will be free from intrusion, data theft
* or loss, or other breaches ("Security Breaches"), and Infineon shall have
* no liability arising out of any Security Breaches. Unless otherwise
* explicitly approved by Infineon, the Software may not be used in any
* application where a failure of the Product or any consequences of the use
* thereof can reasonably be expected to result in personal injury.
*******************************************************************************/

/*******************************************************************************
* Header Files
*******************************************************************************/
#include "inferencing_interface.h"

#include "app_logger.h"

#include "sensory_inferencing.h"
/* RTC dependencies */
#include "cy_time.h"
#include "mtb_hal.h"
#include "cybsp.h"

#include "audio_usb_send_utils.h"

/*******************************************************************************
* Macros
*******************************************************************************/
#define SNSR_DIGITAL_GAIN                 (1)
#define SNSR_AUDIO_SAMPLES                (160)

#define RTC_ACCESS_RETRY_COUNT            (500U)
#define RTC_RETRY_DELAY_MS                (5U)

#define WAKE_WORD_INFER_STAGE             (1)
#define ASR_INFER_STAGE                   (2)
/*******************************************************************************
* Global Variables
*******************************************************************************/
short boosted_data[SNSR_AUDIO_SAMPLES] __attribute__((section(".dtcm_data"), aligned(4))) = {0};

SnsrSession session = NULL;

/*******************************************************************************
* Function Name: rtc_init
********************************************************************************
* Summary:
*    RTC for Sensory Inferencing Engine.
*
*******************************************************************************/

cy_en_rtc_status_t rtc_init(void)
{
    /* Variable used to store return status of RTC API */
    cy_en_rtc_status_t rtc_status;
    uint32_t rtc_access_retry = RTC_ACCESS_RETRY_COUNT;

    static mtb_hal_rtc_t mtb_timer_rtc;
    struct tm *loc_time;
    time_t seconds, new_time_seconds;

    /* RTC block doesn't allow to access, when synchronizing the user registers
    * and the internal actual RTC registers. It will return RTC_BUSY value, if
    * it is not available to update the configuration values. Needs to retry,
    * if it doesn't return CY_RTC_SUCCESS. */

    do
    {
        rtc_status = Cy_RTC_Init(&CYBSP_RTC_config);
        rtc_access_retry--;
        Cy_SysLib_Delay(RTC_RETRY_DELAY_MS);
    } while((rtc_status != CY_RTC_SUCCESS) && (rtc_access_retry != 0));

    Cy_RTC_SetDateAndTimeDirect(00, 00, 00,01,01,25);

    new_time_seconds = 1614231319;

    /* Convert time_t to tm format */
    loc_time = localtime(&new_time_seconds);

    /* Write new time to RTC */
    mtb_hal_rtc_write(&mtb_timer_rtc, loc_time);
    mtb_clib_support_init(&mtb_timer_rtc);


    return rtc_status;
}

/*******************************************************************************
* Function Name: inferencing_engine_init
********************************************************************************
* Summary:
*    Initializes the inferencing engine.
*
*******************************************************************************/
int inferencing_engine_init(inferencing_callback callback_function)
{

/* RTC must be initialized before Sensory library initialization */
    rtc_init();

    session=sensory_init();
    if (session == NULL)
    {
        app_log_print("Sensory Init failed \r\n");
    }

    return 1;

}

/*******************************************************************************
* Function Name: inferencing_engine_deinit
********************************************************************************
* Summary:
*    De-initializes the inferencing engine.
*
*******************************************************************************/
void inferencing_engine_deinit()
{

    return;

}


/*******************************************************************************
* Function Name: inference_processing
********************************************************************************
* Summary:
*    Perform inferencing on the data.
*
*******************************************************************************/
void inference_processing(short *data, int num_samples)
{

    int index = 0;
    for (index = 0; index < SNSR_AUDIO_SAMPLES; index++)
    {
        boosted_data[index] = data[index]*SNSR_DIGITAL_GAIN;
    }
    
    sensory_processing(session, boosted_data, num_samples*2);

    return;

}

/*******************************************************************************
* Function Name: is_inference_license_valid
********************************************************************************
* Summary:
*    Check license of inference library.
*
*******************************************************************************/

int is_inference_license_valid()
{
    return 1;
}

/* [] END OF FILE */
