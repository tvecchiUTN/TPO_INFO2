################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
CPP_SRCS += \
../src/firmware/cr_cpp_config.cpp \
../src/firmware/cr_startup_lpc84x.cpp \
../src/firmware/oscilador.cpp \
../src/firmware/swm.cpp \
../src/firmware/systick.cpp 

C_SRCS += \
../src/firmware/crp.c \
../src/firmware/mtb.c 

S_SRCS += \
../src/firmware/aeabi_romdiv_patch.s 

CPP_DEPS += \
./src/firmware/cr_cpp_config.d \
./src/firmware/cr_startup_lpc84x.d \
./src/firmware/oscilador.d \
./src/firmware/swm.d \
./src/firmware/systick.d 

C_DEPS += \
./src/firmware/crp.d \
./src/firmware/mtb.d 

OBJS += \
./src/firmware/aeabi_romdiv_patch.o \
./src/firmware/cr_cpp_config.o \
./src/firmware/cr_startup_lpc84x.o \
./src/firmware/crp.o \
./src/firmware/mtb.o \
./src/firmware/oscilador.o \
./src/firmware/swm.o \
./src/firmware/systick.o 


# Each subdirectory must supply rules for building sources it contributes
src/firmware/%.o: ../src/firmware/%.s src/firmware/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: MCU Assembler'
	arm-none-eabi-gcc -c -x assembler-with-cpp -D__NEWLIB__ -DDEBUG -D__CODE_RED -DCORE_M0PLUS -D__USE_ROMDIVIDE -D__LPC84X__ -g3 -gdwarf-4 -mcpu=cortex-m0 -mthumb -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

src/firmware/%.o: ../src/firmware/%.cpp src/firmware/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: MCU C++ Compiler'
	arm-none-eabi-c++ -DDEBUG -D__CODE_RED -D__NEWLIB__ -DCORE_M0PLUS -D__MTB_BUFFER_SIZE=256 -D__USE_ROMDIVIDE -DCPP_USE_HEAP -D__LPC84X__ -I"D:\Documentos\Descargas\testing\definitivo\src" -I"D:\Documentos\Descargas\testing\definitivo\src\aplicacion" -I"D:\Documentos\Descargas\testing\definitivo\src\aplicacion\.vscode" -I"D:\Documentos\Descargas\testing\definitivo\src\firmware" -I"D:\Documentos\Descargas\testing\definitivo\src\modulos" -I"D:\Documentos\Descargas\testing\definitivo\src\modulos\01-io" -I"D:\Documentos\Descargas\testing\definitivo\src\modulos\02-gpio" -I"D:\Documentos\Descargas\testing\definitivo\src\modulos\03-IntExt" -I"D:\Documentos\Descargas\testing\definitivo\src\modulos\04-PerifericoTemporizado" -I"D:\Documentos\Descargas\testing\definitivo\src\modulos\05-Timers" -I"D:\Documentos\Descargas\testing\definitivo\src\modulos\06-MultiplesTimers" -I"D:\Documentos\Descargas\testing\definitivo\src\modulos\07-SalidasDigitales" -I"D:\Documentos\Descargas\testing\definitivo\src\modulos\08-EntradasDigitales" -I"D:\Documentos\Descargas\testing\definitivo\src\modulos\09-Display" -I"D:\Documentos\Descargas\testing\definitivo\src\modulos\09-Display\09A-barrido" -I"D:\Documentos\Descargas\testing\definitivo\src\modulos\09-Display\09A-barrido\barrido-interfaz" -I"D:\Documentos\Descargas\testing\definitivo\src\modulos\09-Display\09B-segmentos" -I"D:\Documentos\Descargas\testing\definitivo\src\modulos\09-Display\09B-segmentos\segmentos-interfaz" -I"D:\Documentos\Descargas\testing\definitivo\src\modulos\09-Display\09C-display" -I"D:\Documentos\Descargas\testing\definitivo\src\modulos\10-Teclado" -I"D:\Documentos\Descargas\testing\definitivo\src\modulos\11-Usart" -I"D:\Documentos\Descargas\testing\definitivo\src\modulos\12-lcd" -I"D:\Documentos\Descargas\testing\definitivo\src\modulos\15-DriverStepper" -I"D:\Documentos\Descargas\testing\definitivo\src\modulos\15-DriverStepper\.vscode" -I"D:\Documentos\Descargas\testing\definitivo\src\modulos\16-DfPlayer" -I"D:\Documentos\Descargas\testing\definitivo\src\modulos\16-DfPlayer\.vscode" -O0 -fno-common -g3 -gdwarf-4 -Wall -c -fmessage-length=0 -fno-builtin -ffunction-sections -fdata-sections -fno-rtti -fno-exceptions -fmerge-constants -fmacro-prefix-map="$(<D)/"= -mcpu=cortex-m0 -mthumb -fstack-usage -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.o)" -MT"$(@:%.o=%.d)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

src/firmware/%.o: ../src/firmware/%.c src/firmware/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: MCU C Compiler'
	arm-none-eabi-gcc -DDEBUG -D__CODE_RED -D__NEWLIB__ -DCORE_M0PLUS -D__MTB_BUFFER_SIZE=256 -D__USE_ROMDIVIDE -DCPP_USE_HEAP -D__LPC84X__ -O0 -fno-common -g3 -gdwarf-4 -Wall -c -fmessage-length=0 -fno-builtin -ffunction-sections -fdata-sections -fmerge-constants -fmacro-prefix-map="$(<D)/"= -mcpu=cortex-m0 -mthumb -fstack-usage -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.o)" -MT"$(@:%.o=%.d)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-src-2f-firmware

clean-src-2f-firmware:
	-$(RM) ./src/firmware/aeabi_romdiv_patch.o ./src/firmware/cr_cpp_config.d ./src/firmware/cr_cpp_config.o ./src/firmware/cr_startup_lpc84x.d ./src/firmware/cr_startup_lpc84x.o ./src/firmware/crp.d ./src/firmware/crp.o ./src/firmware/mtb.d ./src/firmware/mtb.o ./src/firmware/oscilador.d ./src/firmware/oscilador.o ./src/firmware/swm.d ./src/firmware/swm.o ./src/firmware/systick.d ./src/firmware/systick.o

.PHONY: clean-src-2f-firmware

