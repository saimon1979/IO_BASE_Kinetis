################################################################################
# Automatically-generated file. Do not edit!
################################################################################

-include ../makefile.local

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS_QUOTED += \
"../Src/Command_Lists.c" \
"../Src/Devices.c" \
"../Src/Functions.c" \
"../Src/Modbus.c" \
"../Src/Tasks.c" \
"../Src/USB_File.c" \
"../Src/USB_Task.c" \
"../Src/main_Task.c" \
"../Src/pid.c" \
"../Src/usb_classes.c" \

C_SRCS += \
../Src/Command_Lists.c \
../Src/Devices.c \
../Src/Functions.c \
../Src/Modbus.c \
../Src/Tasks.c \
../Src/USB_File.c \
../Src/USB_Task.c \
../Src/main_Task.c \
../Src/pid.c \
../Src/usb_classes.c \

OBJS += \
./Src/Command_Lists.o \
./Src/Devices.o \
./Src/Functions.o \
./Src/Modbus.o \
./Src/Tasks.o \
./Src/USB_File.o \
./Src/USB_Task.o \
./Src/main_Task.o \
./Src/pid.o \
./Src/usb_classes.o \

C_DEPS += \
./Src/Command_Lists.d \
./Src/Devices.d \
./Src/Functions.d \
./Src/Modbus.d \
./Src/Tasks.d \
./Src/USB_File.d \
./Src/USB_Task.d \
./Src/main_Task.d \
./Src/pid.d \
./Src/usb_classes.d \

OBJS_QUOTED += \
"./Src/Command_Lists.o" \
"./Src/Devices.o" \
"./Src/Functions.o" \
"./Src/Modbus.o" \
"./Src/Tasks.o" \
"./Src/USB_File.o" \
"./Src/USB_Task.o" \
"./Src/main_Task.o" \
"./Src/pid.o" \
"./Src/usb_classes.o" \

C_DEPS_QUOTED += \
"./Src/Command_Lists.d" \
"./Src/Devices.d" \
"./Src/Functions.d" \
"./Src/Modbus.d" \
"./Src/Tasks.d" \
"./Src/USB_File.d" \
"./Src/USB_Task.d" \
"./Src/main_Task.d" \
"./Src/pid.d" \
"./Src/usb_classes.d" \

OBJS_OS_FORMAT += \
./Src/Command_Lists.o \
./Src/Devices.o \
./Src/Functions.o \
./Src/Modbus.o \
./Src/Tasks.o \
./Src/USB_File.o \
./Src/USB_Task.o \
./Src/main_Task.o \
./Src/pid.o \
./Src/usb_classes.o \


# Each subdirectory must supply rules for building sources it contributes
Src/Command_Lists.o: ../Src/Command_Lists.c
	@echo 'Building file: $<'
	@echo 'Executing target #1 $<'
	@echo 'Invoking: ARM Ltd Windows GCC C Compiler'
	"$(ARMSourceryDirEnv)/arm-none-eabi-gcc" "$<" @"Src/Command_Lists.args" -MMD -MP -MF"$(@:%.o=%.d)" -o"Src/Command_Lists.o"
	@echo 'Finished building: $<'
	@echo ' '

Src/Devices.o: ../Src/Devices.c
	@echo 'Building file: $<'
	@echo 'Executing target #2 $<'
	@echo 'Invoking: ARM Ltd Windows GCC C Compiler'
	"$(ARMSourceryDirEnv)/arm-none-eabi-gcc" "$<" @"Src/Devices.args" -MMD -MP -MF"$(@:%.o=%.d)" -o"Src/Devices.o"
	@echo 'Finished building: $<'
	@echo ' '

Src/Functions.o: ../Src/Functions.c
	@echo 'Building file: $<'
	@echo 'Executing target #3 $<'
	@echo 'Invoking: ARM Ltd Windows GCC C Compiler'
	"$(ARMSourceryDirEnv)/arm-none-eabi-gcc" "$<" @"Src/Functions.args" -MMD -MP -MF"$(@:%.o=%.d)" -o"Src/Functions.o"
	@echo 'Finished building: $<'
	@echo ' '

Src/Modbus.o: ../Src/Modbus.c
	@echo 'Building file: $<'
	@echo 'Executing target #4 $<'
	@echo 'Invoking: ARM Ltd Windows GCC C Compiler'
	"$(ARMSourceryDirEnv)/arm-none-eabi-gcc" "$<" @"Src/Modbus.args" -MMD -MP -MF"$(@:%.o=%.d)" -o"Src/Modbus.o"
	@echo 'Finished building: $<'
	@echo ' '

Src/Tasks.o: ../Src/Tasks.c
	@echo 'Building file: $<'
	@echo 'Executing target #5 $<'
	@echo 'Invoking: ARM Ltd Windows GCC C Compiler'
	"$(ARMSourceryDirEnv)/arm-none-eabi-gcc" "$<" @"Src/Tasks.args" -MMD -MP -MF"$(@:%.o=%.d)" -o"Src/Tasks.o"
	@echo 'Finished building: $<'
	@echo ' '

Src/USB_File.o: ../Src/USB_File.c
	@echo 'Building file: $<'
	@echo 'Executing target #6 $<'
	@echo 'Invoking: ARM Ltd Windows GCC C Compiler'
	"$(ARMSourceryDirEnv)/arm-none-eabi-gcc" "$<" @"Src/USB_File.args" -MMD -MP -MF"$(@:%.o=%.d)" -o"Src/USB_File.o"
	@echo 'Finished building: $<'
	@echo ' '

Src/USB_Task.o: ../Src/USB_Task.c
	@echo 'Building file: $<'
	@echo 'Executing target #7 $<'
	@echo 'Invoking: ARM Ltd Windows GCC C Compiler'
	"$(ARMSourceryDirEnv)/arm-none-eabi-gcc" "$<" @"Src/USB_Task.args" -MMD -MP -MF"$(@:%.o=%.d)" -o"Src/USB_Task.o"
	@echo 'Finished building: $<'
	@echo ' '

Src/main_Task.o: ../Src/main_Task.c
	@echo 'Building file: $<'
	@echo 'Executing target #8 $<'
	@echo 'Invoking: ARM Ltd Windows GCC C Compiler'
	"$(ARMSourceryDirEnv)/arm-none-eabi-gcc" "$<" @"Src/main_Task.args" -MMD -MP -MF"$(@:%.o=%.d)" -o"Src/main_Task.o"
	@echo 'Finished building: $<'
	@echo ' '

Src/pid.o: ../Src/pid.c
	@echo 'Building file: $<'
	@echo 'Executing target #9 $<'
	@echo 'Invoking: ARM Ltd Windows GCC C Compiler'
	"$(ARMSourceryDirEnv)/arm-none-eabi-gcc" "$<" @"Src/pid.args" -MMD -MP -MF"$(@:%.o=%.d)" -o"Src/pid.o"
	@echo 'Finished building: $<'
	@echo ' '

Src/usb_classes.o: ../Src/usb_classes.c
	@echo 'Building file: $<'
	@echo 'Executing target #10 $<'
	@echo 'Invoking: ARM Ltd Windows GCC C Compiler'
	"$(ARMSourceryDirEnv)/arm-none-eabi-gcc" "$<" @"Src/usb_classes.args" -MMD -MP -MF"$(@:%.o=%.d)" -o"Src/usb_classes.o"
	@echo 'Finished building: $<'
	@echo ' '


