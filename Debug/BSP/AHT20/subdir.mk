################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../BSP/AHT20/aht20.c 

OBJS += \
./BSP/AHT20/aht20.o 

C_DEPS += \
./BSP/AHT20/aht20.d 


# Each subdirectory must supply rules for building sources it contributes
BSP/AHT20/%.o BSP/AHT20/%.su BSP/AHT20/%.cyclo: ../BSP/AHT20/%.c BSP/AHT20/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I"D:/Project/STM32_Project/SmartHome_New/Application" -I"D:/Project/STM32_Project/SmartHome_New/BSP" -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-BSP-2f-AHT20

clean-BSP-2f-AHT20:
	-$(RM) ./BSP/AHT20/aht20.cyclo ./BSP/AHT20/aht20.d ./BSP/AHT20/aht20.o ./BSP/AHT20/aht20.su

.PHONY: clean-BSP-2f-AHT20

