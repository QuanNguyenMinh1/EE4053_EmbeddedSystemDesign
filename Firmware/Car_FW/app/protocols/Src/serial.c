/*
 * Serial.c
 *
 *  Created on: Jul 26, 2024
 *      Author: Quan
 */
#include "../protocols/Inc/serial.h"
#include "../protocols/Inc/uart_proto.h"

uint8_t urx_buff[MAX_LEN];
uint8_t utx_buff[MAX_LEN];
//char scmd[4];
char scmd[20];

char scmd_2[20];
char scmd_2_filtered[20];
char scmd_filtered[20];

float fkp;
float fki;
float fkd;
float fkp1;
float fki1;
float fkd1;
float fkp2;
float fki2;
float fkd2;
float fset_point;
float fset_point1;
float fset_point2;

//float faccel_x;
//float faccel_y;
//float faccel_z;
//
//float fgyro_x;
//float fgyro_y;
//float fgyro_z;
//
//float feuler_x;
//float feuler_y;
//float feuler_z;
//
//float fspeed_M1;
//float fspeed_M2;
//float fspeed_M3;
//float fspeed_M4;
//
//float fpwm_M1;
//float fpwm_M2;
//float fpwm_M3;
//float fpwm_M4;
//
//float fcnt_M1;
//float fcnt_M2;
//float fcnt_M3;
//float fcnt_M4;
//
//float fpos_M1;
//float fpos_M2;
//float fpos_M3;
//float fpos_M4;
//
//float fbatt;
//
//float fpulse_line;
//float fpulse_line1;
//float fpulse_line2;
//
//float fdead_zone;
//float fdead_zone1;
//float fdead_zone2;
//
//float fpulse_phase;
//float fpulse_phase1;
//float fpulse_phase2;
//
//float fwheel_diameter;
//float fwheel_diameter1;
//float fwheel_diameter2;
//
//float fr_type;
//float fr_type1;
//float fr_type2;
//
//float faccel_x;
//float faccel_y;
//float faccel_z;
//
//float fgyro_x;
//float fgyro_y;
//float fgyro_z;
//
//float feuler_roll;
//float feuler_pitch;
//float feuler_yaw;
//
////command from Mini PC	-> prefix: g
//float gaccel_x;
//float gaccel_y;
//float gaccel_z;
//
//float ggyro_x;
//float ggyro_y;
//float ggyro_z;
//
//float geuler_roll;
//float geuler_pitch;
//float geuler_yaw;
//
//float gspeed_M1;
//float gspeed_M2;
//float gspeed_M3;
//float gspeed_M4;
//
//float gpwm_M1;
//float gpwm_M2;
//float gpwm_M3;
//float gpwm_M4;
//
//float gcnt_M1;
//float gcnt_M2;
//float gcnt_M3;
//float gcnt_M4;
//
//float gpos_M1;
//float gpos_M2;
//float gpos_M3;
//float gpos_M4;
//
//float gbatt;
//
//float gpulse_line;
//float gpulse_line1;
//float gpulse_line2;
//
//float gdead_zone;
//float gdead_zone1;
//float gdead_zone2;
//
//float gpulse_phase;
//float gpulse_phase1;
//float gpulse_phase2;
//
//float gwheel_diameter;
//float gwheel_diameter1;
//float gwheel_diameter2;
//
//float gr_type;
//float gr_type1;
//float gr_type2;
//
//float gkp;
//float gki;
//float gkd;
//////////////////////////////////
uint8_t urx_index = 0;
uint8_t urx = 0;
PROCESS_t tprocess;
extern uint8_t rxB2B;
uint8_t recent = 0;
//extern uint8_t fault_flag;
static uint32_t lastTick = 0;

extern USART_Handle_t husart3;


void serial_write_com_DMA_Odometry(uint8_t *buf, const char *scmd,
                                   float factual_1, float fkp_1, float fki_1, float fkd_1,
                                   float factual_2, float fkp_2, float fki_2, float fkd_2)
{
    char sFullCmd[120];
    uint16_t txBufLen = 0;

    int len = snprintf(sFullCmd, sizeof(sFullCmd),
                       "%.4s %.2f %.2f %.2f %.2f %.2f %.2f %.2f %.2f",
                       scmd,
                       factual_1, fkp_1, fki_1, fkd_1,
                       factual_2, fkp_2, fki_2, fkd_2);

    if (len <= 0 || len > PROTO_MAX_PAYLOAD)
    {
        return;
    }

    UART_frame_data((uint8_t *)sFullCmd, (uint8_t)len, buf, &txBufLen);

    if (txBufLen > 0 && txBufLen <= USER_USART3_TX_BUF_SIZE)
    {
        USART_TX_DMA(&husart3, buf, txBufLen);
    }
}
