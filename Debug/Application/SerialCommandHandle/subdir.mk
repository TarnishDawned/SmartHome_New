################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Application/SerialCommandHandle/serial_command_handle.c 

OBJS += \
./Application/SerialCommandHandle/serial_command_handle.o 

C_DEPS += \
./Application/SerialCommandHandle/serial_command_handle.d 


# Each subdirectory must supply rules for building sources it contributes
Application/SerialCommandHandle/%.o Application/SerialCommandHandle/%.su Application/SerialCommandHandle/%.cyclo: ../Application/SerialCommandHandle/%.c Application/SerialCommandHandle/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I"D:/Project/STM32_Project/SmartHome_New/Application" -I"D:/Project/STM32_Project/SmartHome_New/BSP" -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Application-2f-SerialCommandHandle

clean-Application-2f-SerialCommandHandle:
	-$(RM) ./Application/SerialCommandHandle/serial_command_handle.cyclo ./Application/SerialCommandHandle/serial_command_handle.d ./Application/SerialCommandHandle/serial_command_handle.o ./Application/SerialCommandHandle/serial_command_handle.su

.PHONY: clean-Application-2f-SerialCommandHandle

