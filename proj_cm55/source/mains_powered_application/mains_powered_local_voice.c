/******************************************************************************
* File Name : mains_powered_local_voice.c
*
* Description :
* sensory deploy application.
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

#include "app_logger.h"
#include "cycfg_pins.h"
#include "cybsp_types.h"
#include "inferencing_task.h"
#include "audio_enhancement_interface.h"
#include "mains_powered_local_voice.h"
#include "pdm_mic_interface.h"
#include "usb_audio_interface.h"
#include "audio_usb_send_utils.h"

#ifdef PROFILER_ENABLE
#if AFE_APP_PROFILE || INFERENCING_PROFILE
#include "cy_afe_profiler.h"
#include "cy_profiler.h"
#endif /* AFE_APP_PROFILE || INFERENCING_PROFILE */
#endif /* PROFILER_ENABLE */
/*******************************************************************************
 * Macros
 ******************************************************************************/

#define MIC_STARTUP_DELAY_MS                                (4200u)

/*******************************************************************************
* Function Name: mains_powered_local_voice
********************************************************************************
* Summary:
* Initialize local voice application for sensory deploy use-case.
*
* Parameters:
*  None
*
* Return:
*  None
*
*******************************************************************************/

void mains_powered_local_voice()
{
    app_core2_boot_log();
#if AFE_APP_PROFILE
    cy_profiler_init();
#endif
#if INFERENCING_PROFILE
    cy_profiler_init();
#endif

    mains_powered_ae_init(AFE_INPUT_NUMBER_CHANNELS);

    mains_powered_inference_engine_init();
    /* Enable USB interface*/
    app_log_print("Initializing USB interface \r\n");
    usb_audio_interface_init();
    usb_send_out_dbg_init_channels();

    app_log_print("\x1b[2J\x1b[;H");

    printf("****************** \
    PSOC Edge MCU: Sensory(TM) Deploy \
    ****************** \r\n\n");


#if AFE_INPUT_SOURCE==AFE_INPUT_SOURCE_MIC
    /* PDM mic initialization. Initialize if PDM mic is choosen as the input-mode.
     * PDM mic data arrives via ISR.
    */
    cy_rslt_t result;
    result = pdm_mic_interface_init();
    if(CY_RSLT_SUCCESS != result)
    {
        app_log_print("PDM initialization failed - Reset the board \r\n");
        CY_ASSERT(0);
    }
#endif /* AFE_INPUT_SOURCE */

    app_log_print("Wake word: Okay Infineon\r\n");
    app_log_print("Waiting for wake word \r\n");

}

/*******************************************************************************
* Function Name: led_off_timer_callback
********************************************************************************
* Summary:
* Callback to turn off LED after timeout.
*
* Parameters:
*  arg: callback argument for timer
*
* Return:
*  None
*
*******************************************************************************/

void led_off_timer_callback(cy_timer_callback_arg_t arg)
{
    Cy_GPIO_Write(CYBSP_LED_GREEN_PORT, CYBSP_LED_GREEN_PIN, CYBSP_LED_STATE_OFF);
    Cy_GPIO_Write(CYBSP_LED_RED_PORT, CYBSP_LED_RED_PIN, CYBSP_LED_STATE_OFF);
}


/* [] END OF FILE */
