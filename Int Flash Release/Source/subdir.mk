################################################################################
# Automatically-generated file. Do not edit!
################################################################################

-include ../makefile.local

# Add inputs and outputs from these tool invocations to the build variables 
OBJS += \
./Source/Command_Lists.o \
./Source/Tasks.o \
./Source/USB_File.o \
./Source/USB_Task.o \
./Source/main_Task.o \
./Source/usb_classes.o \

C_DEPS += \
./Source/Command_Lists.d \
./Source/Tasks.d \
./Source/USB_File.d \
./Source/USB_Task.d \
./Source/main_Task.d \
./Source/usb_classes.d \

OBJS_QUOTED += \
"./Source/Command_Lists.o" \
"./Source/Tasks.o" \
"./Source/USB_File.o" \
"./Source/USB_Task.o" \
"./Source/main_Task.o" \
"./Source/usb_classes.o" \

C_DEPS_QUOTED += \
"./Source/Command_Lists.d" \
"./Source/Tasks.d" \
"./Source/USB_File.d" \
"./Source/USB_Task.d" \
"./Source/main_Task.d" \
"./Source/usb_classes.d" \

OBJS_OS_FORMAT += \
./Source/Command_Lists.o \
./Source/Tasks.o \
./Source/USB_File.o \
./Source/USB_Task.o \
./Source/main_Task.o \
./Source/usb_classes.o \


# Each subdirectory must supply rules for building sources it contributes
Source/Command_Lists.o: $(SRC)/Command_Lists.c
	@echo 'Building file: $<'
	@echo 'Executing target #11 $<'
	@echo 'Invoking: ARM Ltd Windows GCC C Compiler'
	"$(ARMSourceryDirEnv)/arm-none-eabi-gcc" "$<" @"Source/Command_Lists.args" -MMD -MP -MF"$(@:%.o=%.d)" -o"Source/Command_Lists.o"
	@echo 'Finished building: $<'
	@echo ' '

Source/Tasks.o: $(SRC)/Tasks.c
	@echo 'Building file: $<'
	@echo 'Executing target #12 $<'
	@echo 'Invoking: ARM Ltd Windows GCC C Compiler'
	"$(ARMSourceryDirEnv)/arm-none-eabi-gcc" "$<" @"Source/Tasks.args" -MMD -MP -MF"$(@:%.o=%.d)" -o"Source/Tasks.o"
	@echo 'Finished building: $<'
	@echo ' '

Source/USB_File.o: $(SRC)/USB_File.c
	@echo 'Building file: $<'
	@echo 'Executing target #13 $<'
	@echo 'Invoking: ARM Ltd Windows GCC C Compiler'
	"$(ARMSourceryDirEnv)/arm-none-eabi-gcc" "$<" @"Source/USB_File.args" -MMD -MP -MF"$(@:%.o=%.d)" -o"Source/USB_File.o"
	@echo 'Finished building: $<'
	@echo ' '

Source/USB_Task.o: $(SRC)/USB_Task.c
	@echo 'Building file: $<'
	@echo 'Executing target #14 $<'
	@echo 'Invoking: ARM Ltd Windows GCC C Compiler'
	"$(ARMSourceryDirEnv)/arm-none-eabi-gcc" "$<" @"Source/USB_Task.args" -MMD -MP -MF"$(@:%.o=%.d)" -o"Source/USB_Task.o"
	@echo 'Finished building: $<'
	@echo ' '

Source/main_Task.o: $(SRC)/main_Task.c
	@echo 'Building file: $<'
	@echo 'Executing target #15 $<'
	@echo 'Invoking: ARM Ltd Windows GCC C Compiler'
	"$(ARMSourceryDirEnv)/arm-none-eabi-gcc" "$<" @"Source/main_Task.args" -MMD -MP -MF"$(@:%.o=%.d)" -o"Source/main_Task.o"
	@echo 'Finished building: $<'
	@echo ' '

Source/usb_classes.o: $(SRC)/usb_classes.c
	@echo 'Building file: $<'
	@echo 'Executing target #16 $<'
	@echo 'Invoking: ARM Ltd Windows GCC C Compiler'
	"$(ARMSourceryDirEnv)/arm-none-eabi-gcc" "$<" @"Source/usb_classes.args" -MMD -MP -MF"$(@:%.o=%.d)" -o"Source/usb_classes.o"
	@echo 'Finished building: $<'
	@echo ' '


