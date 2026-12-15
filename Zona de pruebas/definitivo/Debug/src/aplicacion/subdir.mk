################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
CPP_SRCS += \
../src/aplicacion/MdE_Ascensor.cpp \
../src/aplicacion/MdE_Comunicacion.cpp \
../src/aplicacion/aplicacion.cpp \
../src/aplicacion/inicializacion.cpp \
../src/aplicacion/main.cpp 

CPP_DEPS += \
./src/aplicacion/MdE_Ascensor.d \
./src/aplicacion/MdE_Comunicacion.d \
./src/aplicacion/aplicacion.d \
./src/aplicacion/inicializacion.d \
./src/aplicacion/main.d 

OBJS += \
./src/aplicacion/MdE_Ascensor.o \
./src/aplicacion/MdE_Comunicacion.o \
./src/aplicacion/aplicacion.o \
./src/aplicacion/inicializacion.o \
./src/aplicacion/main.o 


# Each subdirectory must supply rules for building sources it contributes
src/aplicacion/%.o: ../src/aplicacion/%.cpp src/aplicacion/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: MCU C++ Compiler'
	arm-none-eabi-c++ -DDEBUG -D__CODE_RED -D__NEWLIB__ -DCORE_M0PLUS -D__MTB_BUFFER_SIZE=256 -D__USE_ROMDIVIDE -DCPP_USE_HEAP -D__LPC84X__ -I"D:\Documentos\Descargas\testing\definitivo\src" -I"D:\Documentos\Descargas\testing\definitivo\src\aplicacion" -I"D:\Documentos\Descargas\testing\definitivo\src\aplicacion\.vscode" -I"D:\Documentos\Descargas\testing\definitivo\src\firmware" -I"D:\Documentos\Descargas\testing\definitivo\src\modulos" -I"D:\Documentos\Descargas\testing\definitivo\src\modulos\01-io" -I"D:\Documentos\Descargas\testing\definitivo\src\modulos\02-gpio" -I"D:\Documentos\Descargas\testing\definitivo\src\modulos\03-IntExt" -I"D:\Documentos\Descargas\testing\definitivo\src\modulos\04-PerifericoTemporizado" -I"D:\Documentos\Descargas\testing\definitivo\src\modulos\05-Timers" -I"D:\Documentos\Descargas\testing\definitivo\src\modulos\06-MultiplesTimers" -I"D:\Documentos\Descargas\testing\definitivo\src\modulos\07-SalidasDigitales" -I"D:\Documentos\Descargas\testing\definitivo\src\modulos\08-EntradasDigitales" -I"D:\Documentos\Descargas\testing\definitivo\src\modulos\09-Display" -I"D:\Documentos\Descargas\testing\definitivo\src\modulos\09-Display\09A-barrido" -I"D:\Documentos\Descargas\testing\definitivo\src\modulos\09-Display\09A-barrido\barrido-interfaz" -I"D:\Documentos\Descargas\testing\definitivo\src\modulos\09-Display\09B-segmentos" -I"D:\Documentos\Descargas\testing\definitivo\src\modulos\09-Display\09B-segmentos\segmentos-interfaz" -I"D:\Documentos\Descargas\testing\definitivo\src\modulos\09-Display\09C-display" -I"D:\Documentos\Descargas\testing\definitivo\src\modulos\10-Teclado" -I"D:\Documentos\Descargas\testing\definitivo\src\modulos\11-Usart" -I"D:\Documentos\Descargas\testing\definitivo\src\modulos\12-lcd" -I"D:\Documentos\Descargas\testing\definitivo\src\modulos\15-DriverStepper" -I"D:\Documentos\Descargas\testing\definitivo\src\modulos\15-DriverStepper\.vscode" -I"D:\Documentos\Descargas\testing\definitivo\src\modulos\16-DfPlayer" -I"D:\Documentos\Descargas\testing\definitivo\src\modulos\16-DfPlayer\.vscode" -O0 -fno-common -g3 -gdwarf-4 -Wall -c -fmessage-length=0 -fno-builtin -ffunction-sections -fdata-sections -fno-rtti -fno-exceptions -fmerge-constants -fmacro-prefix-map="$(<D)/"= -mcpu=cortex-m0 -mthumb -fstack-usage -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.o)" -MT"$(@:%.o=%.d)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-src-2f-aplicacion

clean-src-2f-aplicacion:
	-$(RM) ./src/aplicacion/MdE_Ascensor.d ./src/aplicacion/MdE_Ascensor.o ./src/aplicacion/MdE_Comunicacion.d ./src/aplicacion/MdE_Comunicacion.o ./src/aplicacion/aplicacion.d ./src/aplicacion/aplicacion.o ./src/aplicacion/inicializacion.d ./src/aplicacion/inicializacion.o ./src/aplicacion/main.d ./src/aplicacion/main.o

.PHONY: clean-src-2f-aplicacion

