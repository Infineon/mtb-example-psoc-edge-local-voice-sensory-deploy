/******************************************************************************
* File Name : inferencing_task.c
*
* Description :
* Source file for Inference task on CM55.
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
#include "cy_pdl.h"
#include "cycfg.h"
#include "cy_log.h"
#include "cyabs_rtos.h"
#include "cybsp_types.h"
#include "inferencing_task.h"
#include "audio_enhancement_interface.h"

#include "app_logger.h"
#include "rtos.h"
#if INFERENCING_PROFILE
#include "cy_afe_profiler.h"
#include "cy_profiler.h"
#endif /* INFERENCING_PROFILE */

/*******************************************************************************
* Macros
*******************************************************************************/

#define INFERENCING_LOG_CONTROL                         (0)

#if INFERENCING_LOG_CONTROL
#define hp_app_infer_log(format,...)                    printf(format "\r\n",##__VA_ARGS__);
#else
#define hp_app_infer_log(format,...)
#endif /* INFERENCING_LOG_CONTROL */

#define INFERENCING_TASK_PRIORITY                       (2)
#define INFER_QUEUE_SIZE                                (320)

#define INFER_QUEUE_ELEMENTS                            (60)

#define INFER_FRAME_SIZE                                (320)
#define INFERENCING_STACK_SIZE                          (1024*10)

/****************************************************************************
* Global variables
*****************************************************************************/
TaskHandle_t rtos_infer_task;
QueueHandle_t infer_queue_handle;


#if INFERENCING_PROFILE
int32_t sensory_profiling_count=0;
int sensory_frames=0;
int32_t sensory_cycles=0;
#endif /* INFERENCING_PROFILE */

/*******************************************************************************
* Function Name: app_inferencing_callback
********************************************************************************
* Summary:
* Callback function for inferencing library.
* This function is used to print outputs from inferencing library API.
*
* Parameters:
*  function - Function from which callback is called.
*  message - Message to print.
*  parameter - Parameter passed in callback from inferencing library API.
*
* Return:
*  None
*
*******************************************************************************/

void app_inferencing_callback(const char *function, char *message, char *parameter)
{

    if (!strcmp(message,"Timeout")) 
    {
        app_log_print("Wake Word Not Detected -Time out \r\n");
    }
    return;
}
/*******************************************************************************
* Function Name: mains_powered_inference_feed
********************************************************************************
* Summary:
* Feeds audio frames from audio pipeline to inferencing engine.
*
* Parameters:
*  stereo - Audio data.
* 
* Return:
*  None
*
*******************************************************************************/

void mains_powered_inference_feed(short *mono)
{
    inference_processing((short *)mono, INFER_FRAME_SIZE/2);
    return;
}

/*******************************************************************************
* Function Name: mains_powered_inference_engine_init
********************************************************************************
* Summary:
* Initializes inferencing library.
*
* Parameters:
*  None
*
* Return:
*  None
*
*******************************************************************************/

void mains_powered_inference_engine_init()
{

    BaseType_t rtos_task_status;

    infer_queue_handle = xQueueCreate(INFER_QUEUE_ELEMENTS, INFER_QUEUE_SIZE);
    if (infer_queue_handle == NULL)
    {
         app_log_print("Init queue for inferencing queue failed \r\n");
         CY_ASSERT(0);
    }

    /* Initialize ASR  */
    if (!inferencing_engine_init(app_inferencing_callback)) {
        app_log_print("Error in Inference engine initialization \r\n");
    }

    app_log_print("Inference engine initialization completed. ");

    rtos_task_status = xTaskCreate(mains_powered_infer_task, "inferencing_task",
                        INFERENCING_STACK_SIZE, NULL, INFERENCING_TASK_PRIORITY,
                        &rtos_infer_task);

    if (pdPASS != rtos_task_status)
    {
        app_log_print("Inferencing task create failed \r\n");
        CY_ASSERT(0);
    }

 
    return;
}


/*******************************************************************************
* Function Name: mains_powered_infer_task
********************************************************************************
* Summary:
* Inferencing task.
*
* Parameters:
*  None
*
* Return:
*  None
*
*******************************************************************************/

void mains_powered_infer_task(void *arg)
{

   short infer_buffer[INFER_FRAME_SIZE]={0};
   int queue_frames = 0;
    while(1)
    {
        memset(infer_buffer, 0, INFER_FRAME_SIZE*sizeof(short));
        if (pdTRUE == xQueueReceive(infer_queue_handle, (void*)infer_buffer, portMAX_DELAY))
        {

            queue_frames=uxQueueMessagesWaiting(infer_queue_handle);
            //printf("infer queue %d \r\n",queue_frames);

#if INFERENCING_PROFILE
            cy_profiler_start();

            mains_powered_inference_feed(infer_buffer);

            cy_profiler_stop();
            if (sensory_frames<=100)
            {
                sensory_frames++;
                sensory_cycles=cy_profiler_get_cycles();
                sensory_profiling_count+=sensory_cycles;

            } else {
                app_log_print("Inference-Cycles %ld \r\n",(long)(sensory_profiling_count/1000000));
                sensory_frames=0;
                sensory_profiling_count=0;
            }
#else
            mains_powered_inference_feed(infer_buffer);
#endif /* INFERENCING_PROFILE */
        }
    }
}

/*******************************************************************************
* Function Name: mains_powered_inference_engine_deinit
********************************************************************************
* Summary:
* De-initializes inferencing library.
*
* Parameters:
*  None
*
* Return:
*  None
*
*******************************************************************************/

void mains_powered_inference_engine_deinit()
{
    inferencing_engine_deinit();
    return;
}

/* [] END OF FILE */
