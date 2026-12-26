################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../BSP/OLED/font.c \
../BSP/OLED/oled.c 

OBJS += \
./BSP/OLED/font.o \
./BSP/OLED/oled.o 

C_DEPS += \
./BSP/OLED/font.d \
./BSP/OLED/oled.d 


# Each subdirectory must supply rules for building sources it contributes
BSP/OLED/%.o BSP/OLED/%.su BSP/OLED/%.cyclo: ../BSP/OLED/%.c BSP/OLED/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I"D:/Project/STM32_Project/SmartHome_New/Application" -I"D:/Project/STM32_Project/SmartHome_New/BSP" -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-BSP-2f-OLED

clean-BSP-2f-OLED:
	-$(RM) ./BSP/OLED/font.cyclo ./BSP/OLED/font.d ./BSP/OLED/font.o ./BSP/OLED/font.su ./BSP/OLED/oled.cyclo ./BSP/OLED/oled.d ./BSP/OLED/oled.o ./BSP/OLED/oled.su

.PHONY: clean-BSP-2f-OLED

