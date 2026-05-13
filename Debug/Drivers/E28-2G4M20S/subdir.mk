################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
CPP_SRCS += \
../Drivers/E28-2G4M20S/E28-2G4M20S.cpp \
../Drivers/E28-2G4M20S/sx1280-hal.cpp \
../Drivers/E28-2G4M20S/sx1280.cpp 

OBJS += \
./Drivers/E28-2G4M20S/E28-2G4M20S.o \
./Drivers/E28-2G4M20S/sx1280-hal.o \
./Drivers/E28-2G4M20S/sx1280.o 

CPP_DEPS += \
./Drivers/E28-2G4M20S/E28-2G4M20S.d \
./Drivers/E28-2G4M20S/sx1280-hal.d \
./Drivers/E28-2G4M20S/sx1280.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/E28-2G4M20S/%.o Drivers/E28-2G4M20S/%.su Drivers/E28-2G4M20S/%.cyclo: ../Drivers/E28-2G4M20S/%.cpp Drivers/E28-2G4M20S/subdir.mk
	arm-none-eabi-g++ "$<" -mcpu=cortex-m4 -std=gnu++14 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F401xC -c -I../USB_DEVICE/App -I../Drivers/E28-2G4M20S -I../USB_DEVICE/Target -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Middlewares/ST/STM32_USB_Device_Library/Core/Inc -I../Middlewares/ST/STM32_USB_Device_Library/Class/CDC/Inc -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -fno-exceptions -fno-rtti -fno-use-cxa-atexit -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Drivers-2f-E28-2d-2G4M20S

clean-Drivers-2f-E28-2d-2G4M20S:
	-$(RM) ./Drivers/E28-2G4M20S/E28-2G4M20S.cyclo ./Drivers/E28-2G4M20S/E28-2G4M20S.d ./Drivers/E28-2G4M20S/E28-2G4M20S.o ./Drivers/E28-2G4M20S/E28-2G4M20S.su ./Drivers/E28-2G4M20S/sx1280-hal.cyclo ./Drivers/E28-2G4M20S/sx1280-hal.d ./Drivers/E28-2G4M20S/sx1280-hal.o ./Drivers/E28-2G4M20S/sx1280-hal.su ./Drivers/E28-2G4M20S/sx1280.cyclo ./Drivers/E28-2G4M20S/sx1280.d ./Drivers/E28-2G4M20S/sx1280.o ./Drivers/E28-2G4M20S/sx1280.su

.PHONY: clean-Drivers-2f-E28-2d-2G4M20S

