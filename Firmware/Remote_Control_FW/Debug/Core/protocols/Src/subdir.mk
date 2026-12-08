################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/protocols/Src/crc16.c \
../Core/protocols/Src/uart_proto.c 

OBJS += \
./Core/protocols/Src/crc16.o \
./Core/protocols/Src/uart_proto.o 

C_DEPS += \
./Core/protocols/Src/crc16.d \
./Core/protocols/Src/uart_proto.d 


# Each subdirectory must supply rules for building sources it contributes
Core/protocols/Src/%.o Core/protocols/Src/%.su Core/protocols/Src/%.cyclo: ../Core/protocols/Src/%.c Core/protocols/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Core-2f-protocols-2f-Src

clean-Core-2f-protocols-2f-Src:
	-$(RM) ./Core/protocols/Src/crc16.cyclo ./Core/protocols/Src/crc16.d ./Core/protocols/Src/crc16.o ./Core/protocols/Src/crc16.su ./Core/protocols/Src/uart_proto.cyclo ./Core/protocols/Src/uart_proto.d ./Core/protocols/Src/uart_proto.o ./Core/protocols/Src/uart_proto.su

.PHONY: clean-Core-2f-protocols-2f-Src

