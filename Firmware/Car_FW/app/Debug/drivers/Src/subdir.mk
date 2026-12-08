################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../drivers/Src/stm32f103xx_delay_driver.c \
../drivers/Src/stm32f103xx_gpio_driver.c \
../drivers/Src/stm32f103xx_i2c_driver.c \
../drivers/Src/stm32f103xx_iwdg_driver.c \
../drivers/Src/stm32f103xx_rcc_driver.c \
../drivers/Src/stm32f103xx_timer_driver.c \
../drivers/Src/stm32f103xx_usart_driver.c 

OBJS += \
./drivers/Src/stm32f103xx_delay_driver.o \
./drivers/Src/stm32f103xx_gpio_driver.o \
./drivers/Src/stm32f103xx_i2c_driver.o \
./drivers/Src/stm32f103xx_iwdg_driver.o \
./drivers/Src/stm32f103xx_rcc_driver.o \
./drivers/Src/stm32f103xx_timer_driver.o \
./drivers/Src/stm32f103xx_usart_driver.o 

C_DEPS += \
./drivers/Src/stm32f103xx_delay_driver.d \
./drivers/Src/stm32f103xx_gpio_driver.d \
./drivers/Src/stm32f103xx_i2c_driver.d \
./drivers/Src/stm32f103xx_iwdg_driver.d \
./drivers/Src/stm32f103xx_rcc_driver.d \
./drivers/Src/stm32f103xx_timer_driver.d \
./drivers/Src/stm32f103xx_usart_driver.d 


# Each subdirectory must supply rules for building sources it contributes
drivers/Src/%.o drivers/Src/%.su drivers/Src/%.cyclo: ../drivers/Src/%.c drivers/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32F1 -DSTM32F103C8Tx -c -I"D:/ST/STM32CubeIDE_1.13.2/STM32CubeIDE/D/STM32CubeIDE/workspace_1.19.0/EmbeddedSystemDesign_EE4053/FreeRTOS/portable/GCC/ARM_CM3" -I"D:/ST/STM32CubeIDE_1.13.2/STM32CubeIDE/D/STM32CubeIDE/workspace_1.19.0/EmbeddedSystemDesign_EE4053/FreeRTOS/include" -I"D:/ST/STM32CubeIDE_1.13.2/STM32CubeIDE/D/STM32CubeIDE/workspace_1.19.0/EmbeddedSystemDesign_EE4053/Inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-drivers-2f-Src

clean-drivers-2f-Src:
	-$(RM) ./drivers/Src/stm32f103xx_delay_driver.cyclo ./drivers/Src/stm32f103xx_delay_driver.d ./drivers/Src/stm32f103xx_delay_driver.o ./drivers/Src/stm32f103xx_delay_driver.su ./drivers/Src/stm32f103xx_gpio_driver.cyclo ./drivers/Src/stm32f103xx_gpio_driver.d ./drivers/Src/stm32f103xx_gpio_driver.o ./drivers/Src/stm32f103xx_gpio_driver.su ./drivers/Src/stm32f103xx_i2c_driver.cyclo ./drivers/Src/stm32f103xx_i2c_driver.d ./drivers/Src/stm32f103xx_i2c_driver.o ./drivers/Src/stm32f103xx_i2c_driver.su ./drivers/Src/stm32f103xx_iwdg_driver.cyclo ./drivers/Src/stm32f103xx_iwdg_driver.d ./drivers/Src/stm32f103xx_iwdg_driver.o ./drivers/Src/stm32f103xx_iwdg_driver.su ./drivers/Src/stm32f103xx_rcc_driver.cyclo ./drivers/Src/stm32f103xx_rcc_driver.d ./drivers/Src/stm32f103xx_rcc_driver.o ./drivers/Src/stm32f103xx_rcc_driver.su ./drivers/Src/stm32f103xx_timer_driver.cyclo ./drivers/Src/stm32f103xx_timer_driver.d ./drivers/Src/stm32f103xx_timer_driver.o ./drivers/Src/stm32f103xx_timer_driver.su ./drivers/Src/stm32f103xx_usart_driver.cyclo ./drivers/Src/stm32f103xx_usart_driver.d ./drivers/Src/stm32f103xx_usart_driver.o ./drivers/Src/stm32f103xx_usart_driver.su

.PHONY: clean-drivers-2f-Src

