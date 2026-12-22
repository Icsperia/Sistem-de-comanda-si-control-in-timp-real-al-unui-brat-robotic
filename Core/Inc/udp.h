#ifndef __UDP__
#define __UDP__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/

/* USER CODE BEGIN Includes */

#include"lwip/ip_addr.h"
#include "lwip/pbuf.h"
#include "lwip/opt.h"
#include "lwip/udp.h"

/* USER CODE END Includes */

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */


extern QueueHandle_t QueueUDP_Rx;
/* USER CODE BEGIN Prototypes */

typedef struct{
	float x;
	float y;
	float z;
 uint16_t timestamp;
}udp_rxdata_t;


typedef enum {
    MSG_TYPE_ANGLES = 0x01,
    MSG_TYPE_CMD    = 0x02
} msg_type_t;


#pragma pack(push, 1)
typedef struct {
    uint16_t start; 	  // 2 bytes: 0xAA55
    uint8_t  msg_type;    // 1 byte:  tip mesaj
    uint8_t  seq_num;     // 1 byte:  0..255
    float    x;           // 4 bytes
    float    y;           // 4 bytes
    float    z;           // 4 bytes
    uint16_t crc16;       // 2 bytes: CRC calculat pe primii 16 bytes
    uint16_t end;         // 2 bytes: 0x55AA
} udp_frame_t;            // Total: exact 20 bytes
#pragma pack(pop)
void udpServer_init(void);
//static void udp_receive_callback(void *arg, struct udp_pcb *pcb,
//                                struct pbuf *p, const ip_addr_t *addr, u16_t port);


 void udp_transmit( const ip_addr_t *addr, const uint16_t port, float val_base,float val_shoulder, float val_elbow);

 uint16_t udp_receive(udp_rxdata_t *data);
 uint16_t calculate_crc16(const uint8_t *data, uint16_t length);
 void udp_transmit_frame(const ip_addr_t *addr, uint16_t port, uint8_t msg_type, float val_base, float val_shoulder, float val_elbow);
 static void udp_receive_callback(void *arg, struct udp_pcb *pcb,
                                 struct pbuf *p, const ip_addr_t *addr, u16_t port);

/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif
#endif /* __UDP_H__ */
