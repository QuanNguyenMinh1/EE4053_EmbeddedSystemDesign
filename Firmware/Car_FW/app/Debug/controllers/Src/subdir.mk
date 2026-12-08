################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../controllers/Src/pid.c 

OBJS += \
./controllers/Src/pid.o 

C_DEPS += \
./controllers/Src/pid.d 


# Each subdirectory must supply rules for building sources it contributes
controllers/Src/%.o controllers/Src/%.su controllers/Src/%.cyclo: ../controllers/Src/%.c controllers/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32F1 -DSTM32F103C8Tx -c -I"D:/ST/STM32CubeIDE_1.13.2/STM32CubeIDE/D/STM32CubeIDE/workspace_1.19.0/EmbeddedSystemDesign_EE4053/FreeRTOS/portable/GCC/ARM_CM3" -I"D:/ST/STM32CubeIDE_1.13.2/STM32CubeIDE/D/STM32CubeIDE/workspace_1.19.0/EmbeddedSystemDesign_EE4053/FreeRTOS/include" -I"D:/ST/STM32CubeIDE_1.13.2/STM32CubeIDE/D/STM32CubeIDE/workspace_1.19.0/EmbeddedSystemDesign_EE4053/Inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-controllers-2f-Src

clean-controllers-2f-Src:
	-$(RM) ./controllers/Src/pid.cyclo ./controllers/Src/pid.d ./controllers/Src/pid.o ./controllers/Src/pid.su

.PHONY: clean-controllers-2f-Src

