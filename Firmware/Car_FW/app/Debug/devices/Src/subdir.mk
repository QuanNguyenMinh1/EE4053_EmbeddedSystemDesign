################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../devices/Src/bno055.c \
../devices/Src/lcd1602_i2c.c \
../devices/Src/motor.c 

OBJS += \
./devices/Src/bno055.o \
./devices/Src/lcd1602_i2c.o \
./devices/Src/motor.o 

C_DEPS += \
./devices/Src/bno055.d \
./devices/Src/lcd1602_i2c.d \
./devices/Src/motor.d 


# Each subdirectory must supply rules for building sources it contributes
devices/Src/%.o devices/Src/%.su devices/Src/%.cyclo: ../devices/Src/%.c devices/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32F1 -DSTM32F103C8Tx -c -I"D:/ST/STM32CubeIDE_1.13.2/STM32CubeIDE/D/STM32CubeIDE/workspace_1.19.0/EmbeddedSystemDesign_EE4053/FreeRTOS/portable/GCC/ARM_CM3" -I"D:/ST/STM32CubeIDE_1.13.2/STM32CubeIDE/D/STM32CubeIDE/workspace_1.19.0/EmbeddedSystemDesign_EE4053/FreeRTOS/include" -I"D:/ST/STM32CubeIDE_1.13.2/STM32CubeIDE/D/STM32CubeIDE/workspace_1.19.0/EmbeddedSystemDesign_EE4053/Inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-devices-2f-Src

clean-devices-2f-Src:
	-$(RM) ./devices/Src/bno055.cyclo ./devices/Src/bno055.d ./devices/Src/bno055.o ./devices/Src/bno055.su ./devices/Src/lcd1602_i2c.cyclo ./devices/Src/lcd1602_i2c.d ./devices/Src/lcd1602_i2c.o ./devices/Src/lcd1602_i2c.su ./devices/Src/motor.cyclo ./devices/Src/motor.d ./devices/Src/motor.o ./devices/Src/motor.su

.PHONY: clean-devices-2f-Src

