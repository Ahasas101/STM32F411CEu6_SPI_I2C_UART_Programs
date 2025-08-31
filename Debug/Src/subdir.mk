################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Src/8_i2c_data_receive.c \
../Src/syscalls.c \
../Src/sysmem.c 

OBJS += \
./Src/8_i2c_data_receive.o \
./Src/syscalls.o \
./Src/sysmem.o 

C_DEPS += \
./Src/8_i2c_data_receive.d \
./Src/syscalls.d \
./Src/sysmem.d 


# Each subdirectory must supply rules for building sources it contributes
Src/%.o Src/%.su Src/%.cyclo: ../Src/%.c Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32F4 -DSTM32F411CEUx -c -I../Inc -I"D:/Cube_IDE_Workspace/P_4_drivers/BSP" -I"D:/Cube_IDE_Workspace/P_4_drivers/drivers/Src" -I"D:/Cube_IDE_Workspace/P_4_drivers/drivers/Inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Src

clean-Src:
	-$(RM) ./Src/8_i2c_data_receive.cyclo ./Src/8_i2c_data_receive.d ./Src/8_i2c_data_receive.o ./Src/8_i2c_data_receive.su ./Src/syscalls.cyclo ./Src/syscalls.d ./Src/syscalls.o ./Src/syscalls.su ./Src/sysmem.cyclo ./Src/sysmem.d ./Src/sysmem.o ./Src/sysmem.su

.PHONY: clean-Src

