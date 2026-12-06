#ifndef __ENCODER__
#define __ENCODER__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/

/* USER CODE BEGIN Includes */
//#include "udp.h"
//#include"lwip/ip_addr.h"
//#include "lwip/pbuf.h"
//#include "lwip/opt.h"
//#include "lwip/udp.h"

#include "stm32f7xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */



/* USER CODE BEGIN Prototypes */
void encoder_init(TIM_HandleTypeDef*htim3);
uint32_t encoder_get_value(TIM_HandleTypeDef *htim3);

/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif
#endif
