################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (9-2020-q2-update)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Mylib/Src/Car.c \
../Mylib/Src/Hcsr04.c \
../Mylib/Src/Motor.c \
../Mylib/Src/Pwm.c 

OBJS += \
./Lib/Src/Car.o \
./Lib/Src/Hcsr04.o \
./Lib/Src/Motor.o \
./Lib/Src/Pwm.o 

C_DEPS += \
./Lib/Src/Car.d \
./Lib/Src/Hcsr04.d \
./Lib/Src/Motor.d \
./Lib/Src/Pwm.d 


# Each subdirectory must supply rules for building sources it contributes
Lib/Src/Car.o: E:/HocSTM32/Project/Mylib/Src/Car.c Lib/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I"E:/HocSTM32/Project/Mylib/Inc" -I"E:/HocSTM32/Project/Mylib/Src" -I"E:/HocSTM32/Project/Mylib" -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"
Lib/Src/Hcsr04.o: E:/HocSTM32/Project/Mylib/Src/Hcsr04.c Lib/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I"E:/HocSTM32/Project/Mylib/Inc" -I"E:/HocSTM32/Project/Mylib/Src" -I"E:/HocSTM32/Project/Mylib" -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"
Lib/Src/Motor.o: E:/HocSTM32/Project/Mylib/Src/Motor.c Lib/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I"E:/HocSTM32/Project/Mylib/Inc" -I"E:/HocSTM32/Project/Mylib/Src" -I"E:/HocSTM32/Project/Mylib" -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"
Lib/Src/Pwm.o: E:/HocSTM32/Project/Mylib/Src/Pwm.c Lib/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I"E:/HocSTM32/Project/Mylib/Inc" -I"E:/HocSTM32/Project/Mylib/Src" -I"E:/HocSTM32/Project/Mylib" -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

