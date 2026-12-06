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



/* USER CODE BEGIN Prototypes */

typedef struct{
	float x;
	float y;
	float z;
 uint16_t timestamp;
}udp_rxdata_t;

void udpServer_init(void);
 void udp_receive(void *arg, struct udp_pcb *upcb,
                                struct pbuf *p, const ip_addr_t *addr, u16_t port);


 void udp_transmit( const ip_addr_t *addr, const uint16_t port, float val_base,float val_shoulder, float val_elbow);

/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif
#endif /* __UDP_H__ */
