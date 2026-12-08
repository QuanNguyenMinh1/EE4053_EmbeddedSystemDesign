/*
 * motor.h
 *
 *  Created on: Jul 24, 2024
 *      Author: Quan
 */

#ifndef USERCODE_MOTOR_MOTOR_H_
#define USERCODE_MOTOR_MOTOR_H_

#include <stdint.h>
#include <stdlib.h>

#include "../Inc/user_define.h"
#include "../controllers/Inc/pid.h"
#include "../drivers/Inc/stm32f103xx_timer_driver.h"

//#define LIM_CONTROL_OUTPUT_MAX 40
//#define LIM_CONTROL_OUTPUT_MIN -40


//#include "main.h"
typedef struct
{
	uint8_t iid;
	uint32_t ipulse_per_round;
	uint32_t ipulse_per_second;
	int16_t ipulse_per_sampling;
	int16_t icounter;
	int16_t ipre_counter;

	float fround_per_minute;
	float fvelocity;
	float fvelocity_rad_sec;
	float fvelocity_metter_sec;
	float fvelocity_pulse_sec;
	float fvelocity_degree_sec;
	float freference_velocity;
	float fposition;
	float freference_position;
	float fts;

	float fdistance_metters;
} Motor_t;

void motor_reset(Motor_t *tmotor);
void motor_init(Motor_t *tmotor, uint8_t iid);
void motor_deinit(Motor_t *tmotor, uint8_t iid);
void motor_set_duty(Motor_t* tmotor, int32_t iduty);
void motor_read_encoder(Motor_t *tmotor, TIM_Handle_t *htim);
void motor_set_velocity(Motor_t *tmotor, PID_CONTROL_t *tpid_ctrl, float fvelocity);
void motor_set_position(Motor_t *tmotor, PID_CONTROL_t *tpid_ctrl, float fposition);
void motor_balance_control(Motor_t *tmotor, PID_CONTROL_t *pid_angle, PID_CONTROL_t *pid_speed, float freference_angle, float fangle);

#endif /* USERCODE_MOTOR_MOTOR_H_ */
