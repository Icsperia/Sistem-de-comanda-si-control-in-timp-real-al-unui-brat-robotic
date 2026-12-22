#ifndef __CONSTANTS__
#define __CONSTANTS__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/

/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* USER CODE BEGIN Private defines */
#define arm_base 84.0f
#define v_offset 8.2f
#define vertical_articulation 128.0f
#define horizontal_articulation 138.0f
#define PI 3.14159265358979323846264338327950288f

#define UDP_SERVER_PORT 3333
#define RX_BUF_MAX_LEN  50
#define TX_BUF_SIZE     128

#define DEST_IP1_ADDR0      192
#define DEST_IP1_ADDR1      168
#define DEST_IP1_ADDR2      1
#define DEST_IP1_ADDR3      50

#define DEST_IP2_ADDR0   192
#define DEST_IP2_ADDR1   168
#define DEST_IP2_ADDR2   1
#define DEST_IP2_ADDR3   75

#define FRAME_START		0xAA55
#define FRAME_END 		0x55AA
/* USER CODE END Private defines */



/* USER CODE BEGIN Prototypes */
/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif
#endif /*__ GPIO_H__ */
