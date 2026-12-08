#include "../protocols/Inc/uart_proto.h"
#include "../protocols/Inc/crc16.h"

void UART_frame_data(const uint8_t *pu8Src, uint8_t u8Src_len, uint8_t *pu8Dest, uint16_t *pu16Dest_len)
{
    uint16_t idx = 0;
    uint8_t temp[PROTO_MAX_PAYLOAD + 3];

    if (u8Src_len > PROTO_MAX_PAYLOAD) {
        *pu16Dest_len = 0;
        return;
    }

    // 1. Ghép [LEN] + [PAYLOAD]
    temp[0] = u8Src_len;
    memcpy(&temp[1], pu8Src, u8Src_len);
    uint16_t data_len = u8Src_len + 1;

    // 2. Tính CRC16 trên [LEN + PAYLOAD] (dùng hàm crc16_buff có sẵn trong crc16.c)
    uint16_t crc = crc16_buff(temp, data_len);
    temp[data_len]     = (uint8_t)(crc >> 8);   // CRC_H
    temp[data_len + 1] = (uint8_t)(crc & 0xFF); // CRC_L
    uint16_t total_raw = data_len + 2;

    // 3. Đóng gói START + Byte Stuffing + END
    pu8Dest[idx++] = PROTO_START_BYTE;

    for (uint16_t i = 0; i < total_raw; i++) {
        uint8_t b = temp[i];
        if (b == PROTO_START_BYTE || b == PROTO_ESC_BYTE || b == PROTO_END_BYTE) {
            pu8Dest[idx++] = PROTO_ESC_BYTE;
            pu8Dest[idx++] = b ^ 0x20;
        } else {
            pu8Dest[idx++] = b;
        }
    }

    pu8Dest[idx++] = PROTO_END_BYTE;
    *pu16Dest_len = idx;
}

int8_t UART_get_data(const uint8_t *pu8Src, uint16_t u16Src_len, uint8_t *pu8Dest, uint16_t *pu16Dest_len)
{
    // Frame tối thiểu: START(1) + LEN(1) + CRC(2) + END(1) = 5 bytes
    if (u16Src_len < 5 || pu8Src[0] != PROTO_START_BYTE || pu8Src[u16Src_len - 1] != PROTO_END_BYTE) {
        return no_valid;
    }

    uint8_t unescaped[PROTO_MAX_PAYLOAD + 3];
    uint16_t u_idx = 0;

    // 1. Gỡ Byte Stuffing (bỏ START và END)
    for (uint16_t i = 1; i < u16Src_len - 1; i++) {
        if (pu8Src[i] == PROTO_ESC_BYTE) {
            if (++i >= u16Src_len - 1) return no_valid; // Lỗi byte ESC đứng cuối
            unescaped[u_idx++] = pu8Src[i] ^ 0x20;
        } else {
            unescaped[u_idx++] = pu8Src[i];
        }

        if (u_idx >= sizeof(unescaped)) return buffer_small;
    }

    // Sau khi gỡ ESC phải có tối thiểu LEN(1) + CRC(2) = 3 bytes
    if (u_idx < 3) return no_valid;

    // 2. Đọc và đối chiếu byte LEN
    uint8_t payload_len = unescaped[0];
    if (u_idx != (uint16_t)(payload_len + 3)) {
        return false_length_data;
    }

    // 3. Tính và kiểm tra CRC16 trên [LEN + PAYLOAD]
    uint16_t calc_crc = crc16_buff(unescaped, payload_len + 1);
    uint16_t recv_crc = ((uint16_t)unescaped[payload_len + 1] << 8) | unescaped[payload_len + 2];

    if (calc_crc != recv_crc) {
        return false_CRC;
    }

    // 4. Xuất Payload sạch ra ngoài (bỏ byte LEN ở unescaped[0])
    memcpy(pu8Dest, &unescaped[1], payload_len);
    *pu16Dest_len = payload_len;

    return right;
}
