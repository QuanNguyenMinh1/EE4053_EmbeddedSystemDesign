################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../protocols/Src/crc16.c \
../protocols/Src/serial.c \
../protocols/Src/uart_proto.c 

OBJS += \
./protocols/Src/crc16.o \
./protocols/Src/serial.o \
./protocols/Src/uart_proto.o 

C_DEPS += \
./protocols/Src/crc16.d \
./protocols/Src/serial.d \
./protocols/Src/uart_proto.d 


# Each subdirectory must supply rules for building sources it contributes
protocols/Src/%.o protocols/Src/%.su protocols/Src/%.cyclo: ../protocols/Src/%.c protocols/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32F1 -DSTM32F103C8Tx -c -I"D:/ST/STM32CubeIDE_1.13.2/STM32CubeIDE/D/STM32CubeIDE/workspace_1.19.0/EmbeddedSystemDesign_EE4053/FreeRTOS/portable/GCC/ARM_CM3" -I"D:/ST/STM32CubeIDE_1.13.2/STM32CubeIDE/D/STM32CubeIDE/workspace_1.19.0/EmbeddedSystemDesign_EE4053/FreeRTOS/include" -I"D:/ST/STM32CubeIDE_1.13.2/STM32CubeIDE/D/STM32CubeIDE/workspace_1.19.0/EmbeddedSystemDesign_EE4053/Inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-protocols-2f-Src

clean-protocols-2f-Src:
	-$(RM) ./protocols/Src/crc16.cyclo ./protocols/Src/crc16.d ./protocols/Src/crc16.o ./protocols/Src/crc16.su ./protocols/Src/serial.cyclo ./protocols/Src/serial.d ./protocols/Src/serial.o ./protocols/Src/serial.su ./protocols/Src/uart_proto.cyclo ./protocols/Src/uart_proto.d ./protocols/Src/uart_proto.o ./protocols/Src/uart_proto.su

.PHONY: clean-protocols-2f-Src

