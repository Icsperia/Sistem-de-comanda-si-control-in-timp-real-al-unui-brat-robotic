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
#include "FreeRTOS.h"
#include "queue.h"
#include "udp.h"
#include "lwip/ip_addr.h"
#include "lwip/udp.h"
#include "lwip/pbuf.h"
#include "constants.h"
#include "lwip/tcpip.h"
#include <stddef.h>
/* Private variables ---------------------------------------------------------*/
static struct udp_pcb *upcb = NULL;
QueueHandle_t QueueUDP_Rx = NULL;

/* Private function prototypes -----------------------------------------------*/
static void udp_receive_callback(void *arg, struct udp_pcb *pcb,
                                struct pbuf *p, const ip_addr_t *addr, u16_t port);

/* Exported functions --------------------------------------------------------*/

void udpServer_init(void)
{
    err_t err;

    if (QueueUDP_Rx == NULL) {
        QueueUDP_Rx = xQueueCreate(16, sizeof(udp_rxdata_t));
    }
    LOCK_TCPIP_CORE();
    if (upcb == NULL) {
        upcb = udp_new();
    }

    if (upcb == NULL) {
        UNLOCK_TCPIP_CORE();
    	return;
    }

    err = udp_bind(upcb, IP_ADDR_ANY, UDP_SERVER_PORT);

    if (err == ERR_OK) {
        udp_recv(upcb, udp_receive_callback, NULL);
    } else {
        udp_remove(upcb);
        upcb = NULL;
    }
    UNLOCK_TCPIP_CORE();
}

//static void udp_receive_callback(void *arg, struct udp_pcb *pcb,
//                                struct pbuf *p, const ip_addr_t *addr, u16_t port)
//{
//    if (p == NULL) {
//        return;
//    }
//
//    char rx_buf[256];
//    udp_rxdata_t rx_data;
//
//    uint32_t payload_len = (p->tot_len < (sizeof(rx_buf) - 1)) ? p->tot_len : (sizeof(rx_buf) - 1);
//
//    pbuf_copy_partial(p, rx_buf, payload_len, 0);
//    rx_buf[payload_len] = '\0';
//
//    if (sscanf(rx_buf, "%f,%f,%f", &rx_data.x, &rx_data.y, &rx_data.z) == 3) {
//
//
//        if (QueueUDP_Rx != NULL) {
//
//            xQueueSend(QueueUDP_Rx, &rx_data, 10);
//
//        }
//    }
//
//    pbuf_free(p);
//}

//void udp_transmit(const ip_addr_t *addr, const uint16_t port, float val_base, float val_shoulder, float val_elbow)
//{
//    if (upcb == NULL || addr == NULL) {
//        return;
//    }
//
//    struct pbuf *txBuf;
//    char buf[TX_BUF_SIZE];
//
//    int len = snprintf(buf, sizeof(buf), "%.2f,%.2f,%.2f", val_base, val_shoulder, val_elbow);
//
//    if (len <= 0) return;
//
//    LOCK_TCPIP_CORE();
//    txBuf = pbuf_alloc(PBUF_TRANSPORT, len, PBUF_RAM);
//
//    if (txBuf != NULL) {
//        pbuf_take(txBuf, buf, len);
//        udp_sendto(upcb, txBuf, addr, port);
//        pbuf_free(txBuf);
//    }
//    UNLOCK_TCPIP_CORE();
//}
void udp_transmit_frame(const ip_addr_t *addr, uint16_t port, uint8_t msg_type, float val_base, float val_shoulder, float val_elbow)
{
    static uint8_t tx_seq_counter = 0;

    if (upcb == NULL) {
      // printf("UDP ERR: upcb is NULL!\r\n");
        return;
    }
    if (addr == NULL) {
     //  printf("UDP ERR: addr is NULL!\r\n");
        return;
    }

    udp_frame_t frame;
    frame.start    = FRAME_START;
    frame.msg_type = msg_type; // (era hardcodat MSG_TYPE_ANGLES)
    frame.seq_num  = tx_seq_counter++;
    frame.x        = val_base;
    frame.y        = val_shoulder;
    frame.z        = val_elbow;
    frame.crc16    = calculate_crc16((uint8_t *)&frame, offsetof(udp_frame_t, crc16));
    frame.end      = FRAME_END;

    LOCK_TCPIP_CORE();
    struct pbuf *txBuf = pbuf_alloc(PBUF_TRANSPORT, sizeof(udp_frame_t), PBUF_RAM);
    if (txBuf != NULL) {
        pbuf_take(txBuf, &frame, sizeof(udp_frame_t));
        err_t err = udp_sendto(upcb, txBuf, addr, port);
        pbuf_free(txBuf);
//        if (err != ERR_OK) {
//            printf("UDP ERR: sendto failed, err=%d\r\n", err);
     }
//    } else {
//        printf("UDP ERR: pbuf_alloc failed (NULL)!\r\n");
//    }
    UNLOCK_TCPIP_CORE();
}

static void udp_receive_callback(void *arg, struct udp_pcb *pcb,
                                struct pbuf *p, const ip_addr_t *addr, u16_t port)
{
    if (p == NULL) {
        return;
    }


    if (p->tot_len == sizeof(udp_frame_t)) {
        udp_frame_t rx_frame;
        pbuf_copy_partial(p, &rx_frame, sizeof(udp_frame_t), 0);


        if (rx_frame.start == FRAME_START && rx_frame.end == FRAME_END) {
            uint16_t computed_crc = calculate_crc16((uint8_t *)&rx_frame, offsetof(udp_frame_t, crc16));

            if (computed_crc == rx_frame.crc16 && QueueUDP_Rx != NULL) {
                udp_rxdata_t clean_data;
                clean_data.x         = rx_frame.x;
                clean_data.y         = rx_frame.y;
                clean_data.z         = rx_frame.z;
                clean_data.timestamp = rx_frame.seq_num;

                xQueueSend(QueueUDP_Rx, &clean_data, 0);
            }
        }
    }

    pbuf_free(p);
}



uint16_t udp_receive(udp_rxdata_t *data)
{
    if (QueueUDP_Rx == NULL || data == NULL) {
        return 0;
    }

    if (xQueueReceive(QueueUDP_Rx, data, pdMS_TO_TICKS(50)) == pdTRUE) {
        return 1;
    }

    return 0;
}



uint16_t calculate_crc16(const uint8_t *data, uint16_t length)
{
    uint16_t crc = 0xFFFF;

    for (uint16_t i = 0; i < length; i++) {
        crc ^= data[i];
        for (uint8_t j = 0; j < 8; j++) {
            if (crc & 0x0001) {
                crc = (crc >> 1) ^ 0xA001;
            } else {
                crc >>= 1;
            }
        }
    }
    return crc;
}

