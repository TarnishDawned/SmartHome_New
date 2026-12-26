################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../BSP/kkrtc/kk_rtc.c 

OBJS += \
./BSP/kkrtc/kk_rtc.o 

C_DEPS += \
./BSP/kkrtc/kk_rtc.d 


# Each subdirectory must supply rules for building sources it contributes
BSP/kkrtc/%.o BSP/kkrtc/%.su BSP/kkrtc/%.cyclo: ../BSP/kkrtc/%.c BSP/kkrtc/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I"D:/Project/STM32_Project/SmartHome_New/Application" -I"D:/Project/STM32_Project/SmartHome_New/BSP" -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-BSP-2f-kkrtc

clean-BSP-2f-kkrtc:
	-$(RM) ./BSP/kkrtc/kk_rtc.cyclo ./BSP/kkrtc/kk_rtc.d ./BSP/kkrtc/kk_rtc.o ./BSP/kkrtc/kk_rtc.su

.PHONY: clean-BSP-2f-kkrtc

