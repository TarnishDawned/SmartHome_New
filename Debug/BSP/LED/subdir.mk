################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../BSP/LED/led_pwm.c 

OBJS += \
./BSP/LED/led_pwm.o 

C_DEPS += \
./BSP/LED/led_pwm.d 


# Each subdirectory must supply rules for building sources it contributes
BSP/LED/%.o BSP/LED/%.su BSP/LED/%.cyclo: ../BSP/LED/%.c BSP/LED/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I"D:/Project/STM32_Project/SmartHome_New/Application" -I"D:/Project/STM32_Project/SmartHome_New/BSP" -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-BSP-2f-LED

clean-BSP-2f-LED:
	-$(RM) ./BSP/LED/led_pwm.cyclo ./BSP/LED/led_pwm.d ./BSP/LED/led_pwm.o ./BSP/LED/led_pwm.su

.PHONY: clean-BSP-2f-LED

