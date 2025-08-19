################################################################################
# Automatically-generated file. Do not edit!
################################################################################

-include ../makefile.init

RM := rm -rf

# All of the sources participating in the build are defined here
-include sources.mk
-include subdir.mk
-include objects.mk

ifneq ($(MAKECMDGOALS),clean)
ifneq ($(strip $(ASM_DEPS)),)
-include $(ASM_DEPS)
endif
ifneq ($(strip $(S_DEPS)),)
-include $(S_DEPS)
endif
ifneq ($(strip $(S_UPPER_DEPS)),)
-include $(S_UPPER_DEPS)
endif
ifneq ($(strip $(C_DEPS)),)
-include $(C_DEPS)
endif
endif

-include ../makefile.defs

# Add inputs and outputs from these tool invocations to the build variables 
LSS += \
AMIT_GRADUATION_CODE.lss \

FLASH_IMAGE += \
AMIT_GRADUATION_CODE.hex \

EEPROM_IMAGE += \
AMIT_GRADUATION_CODE.eep \

SIZEDUMMY += \
sizedummy \


# All Target
all: AMIT_GRADUATION_CODE.elf secondary-outputs

# Tool invocations
AMIT_GRADUATION_CODE.elf: $(OBJS) $(USER_OBJS)
	@echo 'Building target: $@'
	@echo 'Invoking: AVR C Linker'
	avr-gcc -Wl,-Map,AMIT_GRADUATION_CODE.map -mmcu=atmega32 -o "AMIT_GRADUATION_CODE.elf" $(OBJS) $(USER_OBJS) $(LIBS)
	@echo 'Finished building target: $@'
	@echo ' '

AMIT_GRADUATION_CODE.lss: AMIT_GRADUATION_CODE.elf
	@echo 'Invoking: AVR Create Extended Listing'
	-avr-objdump -h -S AMIT_GRADUATION_CODE.elf  >"AMIT_GRADUATION_CODE.lss"
	@echo 'Finished building: $@'
	@echo ' '

AMIT_GRADUATION_CODE.hex: AMIT_GRADUATION_CODE.elf
	@echo 'Create Flash image (ihex format)'
	-avr-objcopy -R .eeprom -R .fuse -R .lock -R .signature -O ihex AMIT_GRADUATION_CODE.elf  "AMIT_GRADUATION_CODE.hex"
	@echo 'Finished building: $@'
	@echo ' '

AMIT_GRADUATION_CODE.eep: AMIT_GRADUATION_CODE.elf
	@echo 'Create eeprom image (ihex format)'
	-avr-objcopy -j .eeprom --no-change-warnings --change-section-lma .eeprom=0 -O ihex AMIT_GRADUATION_CODE.elf  "AMIT_GRADUATION_CODE.eep"
	@echo 'Finished building: $@'
	@echo ' '

sizedummy: AMIT_GRADUATION_CODE.elf
	@echo 'Invoking: Print Size'
	-avr-size --format=avr --mcu=atmega32 AMIT_GRADUATION_CODE.elf
	@echo 'Finished building: $@'
	@echo ' '

# Other Targets
clean:
	-$(RM) $(FLASH_IMAGE)$(ELFS)$(OBJS)$(ASM_DEPS)$(EEPROM_IMAGE)$(S_DEPS)$(SIZEDUMMY)$(S_UPPER_DEPS)$(LSS)$(C_DEPS) AMIT_GRADUATION_CODE.elf
	-@echo ' '

secondary-outputs: $(LSS) $(FLASH_IMAGE) $(EEPROM_IMAGE) $(SIZEDUMMY)

.PHONY: all clean dependents
.SECONDARY:

-include ../makefile.targets
