################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Application/OledDisplay/oled_display.c 

OBJS += \
./Application/OledDisplay/oled_display.o 

C_DEPS += \
./Application/OledDisplay/oled_display.d 


# Each subdirectory must supply rules for building sources it contributes
Application/OledDisplay/%.o Application/OledDisplay/%.su Application/OledDisplay/%.cyclo: ../Application/OledDisplay/%.c Application/OledDisplay/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I"D:/Project/STM32_Project/SmartHome_New/Application" -I"D:/Project/STM32_Project/SmartHome_New/BSP" -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Application-2f-OledDisplay

clean-Application-2f-OledDisplay:
	-$(RM) ./Application/OledDisplay/oled_display.cyclo ./Application/OledDisplay/oled_display.d ./Application/OledDisplay/oled_display.o ./Application/OledDisplay/oled_display.su

.PHONY: clean-Application-2f-OledDisplay

