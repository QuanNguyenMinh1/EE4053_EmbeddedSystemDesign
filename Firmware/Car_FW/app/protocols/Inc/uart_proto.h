#ifndef __UART_PROTO_H
#define __UART_PROTO_H

#ifdef __cplusplus
 extern "C" {
#endif

#include <stdint.h>
#include <string.h>

#define PROTO_MAX_PAYLOAD       200
#define PROTO_BUFF_SIZE         (PROTO_MAX_PAYLOAD * 2 + 6)

#define PROTO_START_BYTE        0x02 // STX
#define PROTO_ESC_BYTE          0x7E // ESC
#define PROTO_END_BYTE          0x03 // ETX

typedef enum
{
    false_length_data = -4,
    buffer_small      = -3,
    false_CRC         = -2,
    no_valid          = -1,
    right             = 2
} check_frame;

/**
 * @brief Giải mã frame nhận được theo chuẩn [START][LEN][PAYLOAD][CRC_H][CRC_L][END]
 */
int8_t UART_get_data(const uint8_t *pu8Src, uint16_t u16Src_len, uint8_t *pu8Dest, uint16_t *pu16Dest_len);

/**
 * @brief Đóng gói dữ liệu theo chuẩn [START][LEN][PAYLOAD][CRC_H][CRC_L][END]
 */
void UART_frame_data(const uint8_t *pu8Src, uint8_t u8Src_len, uint8_t *pu8Dest, uint16_t *pu16Dest_len);

#ifdef __cplusplus
}
#endif

#endif /* __UART_PROTO_H */
