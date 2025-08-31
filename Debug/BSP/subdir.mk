################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../BSP/LCD.c \
../BSP/ds1307.c 

OBJS += \
./BSP/LCD.o \
./BSP/ds1307.o 

C_DEPS += \
./BSP/LCD.d \
./BSP/ds1307.d 


# Each subdirectory must supply rules for building sources it contributes
BSP/%.o BSP/%.su BSP/%.cyclo: ../BSP/%.c BSP/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32F4 -DSTM32F411CEUx -c -I../Inc -I"D:/Cube_IDE_Workspace/P_4_drivers/BSP" -I"D:/Cube_IDE_Workspace/P_4_drivers/drivers/Src" -I"D:/Cube_IDE_Workspace/P_4_drivers/drivers/Inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=hard -mthumb -o "$@"

clean: clean-BSP

clean-BSP:
	-$(RM) ./BSP/LCD.cyclo ./BSP/LCD.d ./BSP/LCD.o ./BSP/LCD.su ./BSP/ds1307.cyclo ./BSP/ds1307.d ./BSP/ds1307.o ./BSP/ds1307.su

.PHONY: clean-BSP

