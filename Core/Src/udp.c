/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : udp.c
  * @brief          : UDP Server implementation using LwIP RAW API
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include <stdio.h>
#include <string.h>
#include "udp.h"
#include "lwip/ip_addr.h"
#include "lwip/udp.h"
#include "lwip/pbuf.h"
#include "FreeRTOS.h"
#include "queue.h"
#include "constants.h"

/* Private define ------------------------------------------------------------*/
//#define UDP_SERVER_PORT 3333
//#define RX_BUF_MAX_LEN  50
//#define TX_BUF_SIZE     128

/* Private function prototypes -----------------------------------------------*/

/* Exported functions --------------------------------------------------------*/

/**
  * @brief  Inițializează Serverul UDP pe portul definit.
  * @param  None
  * @retval None
  */
 struct udp_pcb *upcb = NULL;
 struct pbuf *p = NULL;

 QueueHandle_t QueueUDP_Rx;
void udpServer_init(void)
{

    err_t err;

    /* 1. Alocare control block UDP nou */
    if (upcb == NULL) {
    	upcb = udp_new();
     }

    if (upcb == NULL) {
        return;
    }

    /* 2. Legare pe orice interfață locală (IP_ADDR_ANY) pe portul 3333 */
    err = udp_bind(upcb, IP_ADDR_ANY, UDP_SERVER_PORT);

    /* 3. Înregistrare callback pentru recepție dacă bind-ul a reușit */
    if (err == ERR_OK) {
        udp_recv(upcb, udp_receive, NULL);
    } else {
        udp_remove(upcb);
    }
} /* <--- Acolada care lipsea la udpServer_init */

/**
  * @brief  Callback numit automat de LwIP la primirea unui pachet UDP.
  */
  void udp_receive(void *arg, struct udp_pcb *upcb,
                                struct pbuf *p, const ip_addr_t *addr, u16_t port)
{
    /* Protecție împotriva pachetelor goale */
    if (p == NULL) {
        return;
    }

char rx_buf[256];
    udp_rxdata_t rx_data;

    uint16_t payload_len = (p->tot_len < RX_BUF_MAX_LEN) ? p->tot_len : RX_BUF_MAX_LEN;

    pbuf_copy_partial(p, rx_buf, payload_len,0);

    if(sscanf(rx_buf, ".2f, .2f,.2f", &rx_data.x, &rx_data.y, &rx_data.z)==3){

    	rx_data.timestamp = xTaskGetTickCountFromISR();
    			 BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    			 xQueueOverwriteFromISR(QueueUDP_Rx, &rx_data, &xHigherPriorityTaskWoken);
    			 portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
    }



    pbuf_free(p);
}

 void udp_transmit( const ip_addr_t *addr, const uint16_t port, float val_base,float val_shoulder, float val_elbow)
{

	if (upcb == NULL || addr == NULL) {
	        return;
	    }

	struct pbuf *txBuf ;
	char buf [TX_BUF_SIZE];

	int len = snprintf(buf, sizeof(buf), "%.2f\n,%.2f\n,%.2f\n", val_base, val_shoulder,  val_elbow);

	txBuf = pbuf_alloc(PBUF_TRANSPORT, len, PBUF_RAM);

	if(txBuf != NULL){
		pbuf_take (txBuf, buf, len);
		udp_sendto(upcb, txBuf, addr, port);
		pbuf_free(txBuf);


	}





}



