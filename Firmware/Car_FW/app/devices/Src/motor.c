/*
 * motor.c
 *
 *  Created on: Jul 24, 2024
 *      Author: Quan
 */

#include "../devices/Inc/motor.h"

void motor_reset(Motor_t *tmotor)
{
    if (tmotor == NULL) {
        // Handle null pointer error
        return;
    }
	tmotor->iid = 0;
	tmotor->ipulse_per_round = 0;
	tmotor->ipulse_per_sampling = 0;
	tmotor->ipulse_per_second = 0;
	tmotor->icounter = 0;
	tmotor->ipre_counter = 0;
//	tmotor->inumber_of_pulse = 0;
	tmotor->fposition = 0;
	tmotor->fvelocity = 0;
	tmotor->fround_per_minute = 0;
	tmotor->fts = 0;
}

void motor_init(Motor_t *tmotor, uint8_t iid)
{
    if (tmotor == NULL) {
        // Handle null pointer error
        return;
    }
	motor_reset(tmotor); // truyen dia chi tmotor vo roi thi bay gio no ban than no da la dia chi roi nen ko can "&"
	tmotor->iid = iid;
}

void motor_deinit(Motor_t *tmotor, uint8_t iid)
{
    if (tmotor == NULL) {
        // Handle null pointer error
        return;
    }

    switch (iid) {
		case 1:
			MOTOR1_FORWARD_DUTY_CYCLE_REGISTER = 0;
			MOTOR1_BACKWARD_DUTY_CYCLE_REGISTER = 0;
			break;
		case 2:
		    MOTOR2_FORWARD_DUTY_CYCLE_REGISTER = 0;
		    MOTOR2_BACKWARD_DUTY_CYCLE_REGISTER = 0;
			break;
	}
}

void motor_read_encoder(Motor_t *tmotor, TIM_Handle_t *htim)
{
    if (tmotor == NULL || htim == NULL || htim->pTIMx == NULL) return;

    tmotor->icounter = htim->pTIMx->CNT;
    tmotor->fvelocity = 0.0f;
    uint16_t arr = htim->pTIMx->ARR;

    // Bit 4 trong CR1 báo hướng đếm DOWN (1) hoặc UP (0)
    uint8_t is_counting_down = (htim->pTIMx->CR1 & (1 << 4)) ? 1 : 0;

    int32_t diff = (int32_t)tmotor->icounter - (int32_t)tmotor->ipre_counter;

    if (diff > 0)
    {
        if (is_counting_down)
        {
            tmotor->ipulse_per_sampling = ((int32_t)tmotor->icounter - (int32_t)arr) - (int32_t)tmotor->ipre_counter;
        }
        else
        {
            tmotor->ipulse_per_sampling = diff;
        }
    }
    else if (diff < 0)
    {
        if (is_counting_down)
        {
            tmotor->ipulse_per_sampling = diff;
        }
        else
        {
            tmotor->ipulse_per_sampling = ((int32_t)tmotor->icounter + (int32_t)arr) - (int32_t)tmotor->ipre_counter;
        }
    }
    else
    {
        tmotor->ipulse_per_sampling = 0;
    }

    tmotor->fround_per_minute = ((float)tmotor->ipulse_per_sampling / SAMPLING_TIME) / 4.0f / (float)PPR * 60.0f;
    tmotor->fposition += (tmotor->ipulse_per_sampling / 4.0f) / (float)PPR * A_CIRCLE_IN_DEGREES;

    tmotor->fvelocity_pulse_sec = (float)tmotor->ipulse_per_sampling / tmotor->fts;
    tmotor->fvelocity_rad_sec = (float)tmotor->ipulse_per_sampling / ((float)PPR * 4.0f * tmotor->fts) * (2.0f * M_PI);
    tmotor->fvelocity_degree_sec = (tmotor->fvelocity_rad_sec * 180.0f) / M_PI;
    tmotor->fvelocity_metter_sec = tmotor->fvelocity_rad_sec * WHEEL_RADIUS;
    tmotor->fdistance_metters = (tmotor->ipulse_per_sampling * 2.0f * M_PI * WHEEL_RADIUS) / (float)PPR;
    tmotor->fvelocity = tmotor->fvelocity_metter_sec;

    tmotor->fts = SAMPLING_TIME;
    tmotor->ipre_counter = tmotor->icounter;
}

void motor_set_duty(Motor_t *tmotor, int32_t iduty)
{
	if (iduty >=0)
	{
		if (tmotor->iid == MOTOR1)
		{
			MOTOR1_FORWARD_DUTY_CYCLE_REGISTER = iduty;
			MOTOR1_BACKWARD_DUTY_CYCLE_REGISTER = 0;
		}
		else
		{
			MOTOR2_FORWARD_DUTY_CYCLE_REGISTER = iduty;
			MOTOR2_BACKWARD_DUTY_CYCLE_REGISTER = 0;
		}
	}
	else
	{
		if (tmotor->iid == MOTOR1)
		{
			MOTOR1_FORWARD_DUTY_CYCLE_REGISTER = 0;
			MOTOR1_BACKWARD_DUTY_CYCLE_REGISTER = (-iduty);
		}
		else
		{
			MOTOR2_FORWARD_DUTY_CYCLE_REGISTER = 0;
			MOTOR2_BACKWARD_DUTY_CYCLE_REGISTER = (-iduty);
		}
	}
}

void motor_set_velocity(Motor_t *tmotor, PID_CONTROL_t *tpid_ctrl, float fvelocity)
{
	if (tmotor == NULL || tpid_ctrl == NULL)
	{
		return;
	}

	tmotor->freference_velocity = fvelocity;
	motor_set_duty(tmotor, (int)pid_compute(tpid_ctrl, tmotor->freference_velocity, tmotor->fvelocity));
}

void motor_set_position(Motor_t *tmotor, PID_CONTROL_t *tpid_ctrl, float fposition)
{
    if (tmotor == NULL || tpid_ctrl == NULL)
    {
        // Handle null pointer error
        return;
    }

    tmotor->freference_position = fposition;
    motor_set_duty(tmotor, (int)pid_compute(tpid_ctrl, tmotor->freference_position, tmotor->fposition));
}

void motor_balance_control(Motor_t *tmotor,
                           PID_CONTROL_t *pid_angle,
                           PID_CONTROL_t *pid_speed,
                           float freference_angle,
						   float fangle)
{
    if (tmotor == NULL || pid_angle == NULL || pid_speed == NULL)
    {
        return; // bảo vệ con trỏ NULL
    }

    // 1. Đọc cảm biến
//    float angle_actual = mpu6050_get_angle();     // góc hiện tại từ MPU6050
//    float speed_actual = encoder_get_speed();     // tốc độ hiện tại từ encoder

    // 2. PID vòng ngoài (Angle PID)
    float speed_setpoint = pid_compute(pid_angle, freference_angle, fangle);

    // 3. PID vòng trong (Speed PID)
    float control_output = pid_compute(pid_speed, speed_setpoint, tmotor->freference_velocity);

    // 4. Giới hạn output theo Timer Period
//    if (control_output > PID_CONTROLLER_LIMIT_MAX)
//    {
//        control_output = PID_CONTROLLER_LIMIT_MAX;
//    }
//    else if (control_output < PID_CONTROLLER_LIMIT_MIN)
//    {
//        control_output = PID_CONTROLLER_LIMIT_MIN;
//    }
    if (control_output > LIM_CONTROL_OUTPUT_MAX)
    {
        control_output = LIM_CONTROL_OUTPUT_MAX;
    }
    else if (control_output < -LIM_CONTROL_OUTPUT_MAX)
    {
        control_output = -LIM_CONTROL_OUTPUT_MAX;
    }
    // 5. Xuất PWM (ép kiểu int)
    motor_set_duty(tmotor, (int)control_output);
}
