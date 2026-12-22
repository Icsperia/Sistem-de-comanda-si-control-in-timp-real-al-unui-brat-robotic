/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : freertos.c
  * @brief          : Code for FreeRTOS applications
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include "lwip/netif.h"
#include "lwip/ip4_addr.h"
#include "ethernetif.h"
#include "netif/etharp.h"
#include "lwip.h"
#include "udp.h"
#include "adc.h"
#include "i2c.h"
#include "constants.h"
#include "inverse_kinematic.h"
#include "ssd1306.h"
#include "encoder.h"

extern struct netif gnetif;
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
typedef struct {
    float x1, y1, x2, y2;
    uint32_t ts;
} Joysticks;
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define ADC_TIMEOUT_MS  10
#define ADC_MAX_RAW     4095.0f
#define ADC_VREF        3.3f
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */
/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */
QueueHandle_t QueueJoysticks;
QueueHandle_t QueueIK;
QueueHandle_t QueueReceiveData;

/* Declarare variabile globale de stare */
joint_angles current_angles;
Joysticks current_joysticks;
udp_rxdata_t rxdata_t;

/* Periferice externe */
extern ADC_HandleTypeDef hadc1;
extern ADC_HandleTypeDef hadc3;
extern UART_HandleTypeDef huart3;
extern ETH_HandleTypeDef heth;
extern I2C_HandleTypeDef hi2c1;
extern TIM_HandleTypeDef htim3;
/* USER CODE END Variables */
osThreadId defaultTaskHandle;
osThreadId ADC_ReadingsHandle;
osThreadId debugging_taskHandle;
osThreadId send_packetsHandle;
osThreadId receive_packetsHandle;

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */
static float Read_Analogic_Pin(ADC_HandleTypeDef *hadc, uint32_t channel);
/* USER CODE END FunctionPrototypes */

void StartDefaultTask(void const * argument);
void StartAdcReadings(void const * argument);
void Start_debugging_task(void const * argument);
void Start_send_packets(void const * argument);
void Start_receive_packets(void const * argument);

extern void MX_LWIP_Init(void);
void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/* GetIdleTaskMemory prototype (linked to static allocation support) */
void vApplicationGetIdleTaskMemory( StaticTask_t **ppxIdleTaskTCBBuffer, StackType_t **ppxIdleTaskStackBuffer, uint32_t *pulIdleTaskStackSize );

/* USER CODE BEGIN GET_IDLE_TASK_MEMORY */
static StaticTask_t xIdleTaskTCBBuffer;
static StackType_t xIdleStack[configMINIMAL_STACK_SIZE];

void vApplicationGetIdleTaskMemory( StaticTask_t **ppxIdleTaskTCBBuffer, StackType_t **ppxIdleTaskStackBuffer, uint32_t *pulIdleTaskStackSize )
{
  *ppxIdleTaskTCBBuffer = &xIdleTaskTCBBuffer;
  *ppxIdleTaskStackBuffer = &xIdleStack[0];
  *pulIdleTaskStackSize = configMINIMAL_STACK_SIZE;
}
/* USER CODE END GET_IDLE_TASK_MEMORY */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  QueueJoysticks = xQueueCreate(1, sizeof(Joysticks));
  QueueIK        = xQueueCreate(1, sizeof(joint_angles));
  QueueReceiveData        = xQueueCreate(16, sizeof(rxdata_t));
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* definition and creation of defaultTask */
  osThreadDef(defaultTask, StartDefaultTask, osPriorityNormal, 0, 1024);
  defaultTaskHandle = osThreadCreate(osThread(defaultTask), NULL);

  /* definition and creation of ADC_Readings */
  osThreadDef(ADC_Readings, StartAdcReadings, osPriorityNormal, 0, 512);
  ADC_ReadingsHandle = osThreadCreate(osThread(ADC_Readings), NULL);

  /* definition and creation of debugging_task */
  osThreadDef(debugging_task, Start_debugging_task, osPriorityNormal, 0, 1024);
  debugging_taskHandle = osThreadCreate(osThread(debugging_task), NULL);

  /* definition and creation of send_packets */
  osThreadDef(send_packets, Start_send_packets, osPriorityNormal, 0, 1024);
  send_packetsHandle = osThreadCreate(osThread(send_packets), NULL);

  /* definition and creation of receive_packets */
  osThreadDef(receive_packets, Start_receive_packets, osPriorityIdle, 0, 1024);
  receive_packetsHandle = osThreadCreate(osThread(receive_packets), NULL);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

}

/* USER CODE BEGIN Header_StartDefaultTask */
/**
  * @brief  Function implementing the defaultTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void const * argument)
{
  /* init code for LWIP */
  MX_LWIP_Init();
  netif_set_link_up(&gnetif);
  /* USER CODE BEGIN StartDefaultTask */
  osDelay(2000);
  udpServer_init();
  encoder_init(&htim3);

  uint8_t oled_ok = 0;
  udp_rxdata_t received_data;
  joint_angles local_angles;
  printf("hello \n\r");
  if (HAL_I2C_IsDeviceReady(&hi2c1, 0x78, 2, 100) == HAL_OK) {
      if (ssd1306_Init(&hi2c1) == 0) {
          oled_ok = 1;
//          ssd1306_Fill(Black);
//          ssd1306_SetCursor(0, 0);
//          ssd1306_WriteString("OLED Ready!", Font_7x10, White);
//          ssd1306_UpdateScreen(&hi2c1);
      }
}

  char buf[16];
 char coor_buf[32];
  for(;;)
  {
      uint32_t encoder_data = encoder_get_value(&htim3);


      if (xQueuePeek(QueueIK, &local_angles, pdMS_TO_TICKS(10)) == pdTRUE)
     	      {

     	    	  xQueueReceive(QueueIK, &local_angles, 10);
     	    	  //Send/Receive
//     	          float val_base     = current_angles.base;
//     	          float val_shoulder = current_angles.shoulder;
//     	          float val_elbow    = current_angles.elbow;

                 }
                     if (oled_ok) {
                              ssd1306_Fill(Black);


                              ssd1306_SetCursor(0, 0);
                              ssd1306_WriteString("System OK", Font_7x10, White);


                              ssd1306_SetCursor(0, 14);
                              snprintf(buf, sizeof(buf), "Enc: %lu", (unsigned long)encoder_data);
                              ssd1306_WriteString(buf, Font_7x10, White);


                              ssd1306_SetCursor(0, 28);
                              snprintf(coor_buf, sizeof(coor_buf), "X: %.2f", local_angles.base);
                              ssd1306_WriteString(coor_buf, Font_7x10, White);


                              ssd1306_SetCursor(0, 40);
                              snprintf(coor_buf, sizeof(coor_buf), "Y: %.2f", local_angles.shoulder);
                              ssd1306_WriteString(coor_buf, Font_7x10, White);


                              ssd1306_SetCursor(0, 52);
                              snprintf(coor_buf, sizeof(coor_buf), "Z: %.2f", local_angles.elbow);
                              ssd1306_WriteString(coor_buf, Font_7x10, White);

                              ssd1306_UpdateScreen(&hi2c1);
                          }


      osDelay(100);
  }
  /* USER CODE END StartDefaultTask */
}

/* USER CODE BEGIN Header_StartAdcReadings */
/**
* @brief Function implementing the ADC_Readings thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartAdcReadings */
void StartAdcReadings(void const * argument)
{
  /* USER CODE BEGIN StartAdcReadings */
  Joysticks joysticks;
  joint_angles joint;
  uint32_t PreviousWakeTime = osKernelSysTick();

  for(;;)
  {
      float b_x1 = Read_Analogic_Pin(&hadc1, ADC_CHANNEL_3);
      float b_y1 = Read_Analogic_Pin(&hadc1, ADC_CHANNEL_10);
      float b_x2 = Read_Analogic_Pin(&hadc3, ADC_CHANNEL_13);
      float b_y2 = Read_Analogic_Pin(&hadc3, ADC_CHANNEL_9);

      joysticks.x1 = map(b_x1, -3.3f, 3.3f, -82.0f,  82.0f);
      joysticks.y1 = map(b_y1, -3.3f, 3.3f, -128.0f, 128.0f);
      joysticks.x2 = map(b_x2, -3.3f, 3.3f, -138.0f, 138.0f);
      joysticks.y2 = map(b_y2, -3.3f, 3.3f, -138.0f, 138.0f);
      joysticks.ts = xTaskGetTickCount();

      joint = inverse_kinematic(PI, arm_base, v_offset, vertical_articulation,
                                horizontal_articulation, joysticks.x1, joysticks.y1, joysticks.x2);
      joint.tick = xTaskGetTickCount();

      xQueueOverwrite(QueueIK, &joint);
      xQueueSend(QueueJoysticks, &joysticks, 10);

      osDelayUntil(&PreviousWakeTime, 20);
  }
  /* USER CODE END StartAdcReadings */
}

/* USER CODE BEGIN Header_Start_debugging_task */
/**
* @brief Function implementing the debugging_task thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_Start_debugging_task */
void Start_debugging_task(void const * argument)
{
  /* USER CODE BEGIN Start_debugging_task */
//udp_rxdata_t received_data;
	  for(;;)
	  {
//		  if (xQueueReceive(QueueReceiveData, &received_data, pdMS_TO_TICKS(10)) == pdTRUE)
//			      {
//
//
//			    	  //Send/Receive

//					  while(udp_receive(&received_data)==1){
//						   float val_base     =  received_data.x;
//						   float val_shoulder =  received_data.y;
//					       float val_elbow    =received_data.z;
//
//						 // xQueueReceive(QueueReceiveData, &received_data, 10);
//			printf("%.2f,%.2f,%.2f \n\r",val_base,val_shoulder,val_elbow);
//				    }

					  osDelay(10);

		  }






  /* USER CODE END Start_debugging_task */
}

/* USER CODE BEGIN Header_Start_send_packets */
/**
* @brief Function implementing the send_packets thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_Start_send_packets */
void Start_send_packets(void const * argument)
{
  /* USER CODE BEGIN Start_send_packets */
	 osDelay(3000);

	  ip_addr_t dest_ip1,dest_ip2 ;
	  IP_ADDR4(&dest_ip1, DEST_IP1_ADDR0, DEST_IP1_ADDR1, DEST_IP1_ADDR2, DEST_IP1_ADDR3);
	  IP_ADDR4(&dest_ip2, DEST_IP2_ADDR0, DEST_IP2_ADDR1, DEST_IP2_ADDR2, DEST_IP2_ADDR3);

	  printf("DEST=%s | LINK=%d | UP=%d\r\n",
	         ip4addr_ntoa(&dest_ip1),
	         netif_is_link_up(&gnetif),
	         netif_is_up(&gnetif));
	  uint32_t PreviousWakeTime = osKernelSysTick();
	  joint_angles local_angles;
	  for(;;)
	  {
	      if (xQueuePeek(QueueIK, &local_angles, pdMS_TO_TICKS(10)) == pdTRUE)
	      {

	    	  xQueueReceive(QueueIK, &local_angles, 100);
	    	  //Send/Receive
	          float val_base     = local_angles.base;
	          float val_shoulder = local_angles.shoulder;
	          float val_elbow    = local_angles.elbow;
	          udp_transmit_frame(&dest_ip1, UDP_SERVER_PORT, MSG_TYPE_ANGLES, val_base, val_shoulder,  val_elbow);
	          udp_transmit_frame(&dest_ip2, UDP_SERVER_PORT, MSG_TYPE_ANGLES, val_base, val_shoulder,  val_elbow);
	          //printf("TX -> %.1f, %.1f, %.1f\r\n", val_base, val_shoulder, val_elbow);

	      }
	      osDelayUntil(&PreviousWakeTime, 50);
	  }
  /* USER CODE END Start_send_packets */
}

/* USER CODE BEGIN Header_Start_receive_packets */
/**
* @brief Function implementing the receive_packets thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_Start_receive_packets */
void Start_receive_packets(void const * argument)
{
  /* USER CODE BEGIN Start_receive_packets */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END Start_receive_packets */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/**
  * @brief  Citește valoarea analogică a unui canal specific și o convertește în Volți.
  */
static float Read_Analogic_Pin(ADC_HandleTypeDef *hadc, uint32_t channel)
{
  ADC_ChannelConfTypeDef sConfig = {0};
  uint32_t raw_value = 0;

  sConfig.Channel      = channel;
  sConfig.Rank         = 1;
  sConfig.SamplingTime = ADC_SAMPLETIME_56CYCLES;

  if (HAL_ADC_ConfigChannel(hadc, &sConfig) != HAL_OK) {
    return -1.0f;
  }

  HAL_ADC_Start(hadc);
  if (HAL_ADC_PollForConversion(hadc, ADC_TIMEOUT_MS) == HAL_OK) {
    raw_value = HAL_ADC_GetValue(hadc);
  }
  HAL_ADC_Stop(hadc);

  return ((float)raw_value * ADC_VREF) / ADC_MAX_RAW;
}

/**
  * @brief Redirecționare printf către UART3
  */
int _write(int file, char *ptr, int len)
{
  HAL_UART_Transmit(&huart3, (uint8_t *)ptr, len, HAL_MAX_DELAY);
  return len;
}
/* USER CODE END Application */

