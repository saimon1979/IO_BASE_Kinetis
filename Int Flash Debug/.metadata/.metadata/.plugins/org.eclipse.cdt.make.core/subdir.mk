################################################################################
# Automatically-generated file. Do not edit!
################################################################################

-include ../../../../makefile.local

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS_QUOTED += \
"../.metadata/.metadata/.plugins/org.eclipse.cdt.make.core/specs.c" \

C_SRCS += \
../.metadata/.metadata/.plugins/org.eclipse.cdt.make.core/specs.c \

OBJS += \
./.metadata/.metadata/.plugins/org.eclipse.cdt.make.core/specs.o \

OBJS_QUOTED += \
"./.metadata/.metadata/.plugins/org.eclipse.cdt.make.core/specs.o" \

C_DEPS += \
./.metadata/.metadata/.plugins/org.eclipse.cdt.make.core/specs.d \

OBJS_OS_FORMAT += \
./.metadata/.metadata/.plugins/org.eclipse.cdt.make.core/specs.o \

C_DEPS_QUOTED += \
"./.metadata/.metadata/.plugins/org.eclipse.cdt.make.core/specs.d" \


# Each subdirectory must supply rules for building sources it contributes
.metadata/.metadata/.plugins/org.eclipse.cdt.make.core/specs.o: ../.metadata/.metadata/.plugins/org.eclipse.cdt.make.core/specs.c
	@echo 'Building file: $<'
	@echo 'Executing target #16 $<'
	@echo 'Invoking: ARM Ltd Windows GCC C Compiler'
	"$(ARMSourceryDirEnv)/arm-none-eabi-gcc" "$<" @".metadata/.metadata/.plugins/org.eclipse.cdt.make.core/specs.args" -MMD -MP -MF"$(@:%.o=%.d)" -o".metadata/.metadata/.plugins/org.eclipse.cdt.make.core/specs.o"
	@echo 'Finished building: $<'
	@echo ' '


