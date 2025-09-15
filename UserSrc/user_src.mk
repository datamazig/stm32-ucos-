USER_SRC = ./UserSrc

#==============================================================================
# OS
# INCLUDES: Note that the -I is required.
#==============================================================================
UCOS_V308 = $(USER_SRC)/uCOS_v3.08
C_INCLUDES += -I$(UCOS_V308)
C_INCLUDES += -I$(UCOS_V308)/uC_BSP
C_INCLUDES += -I$(UCOS_V308)/uC_CONFIG
C_INCLUDES += -I$(UCOS_V308)/uC-CPU
C_INCLUDES += -I$(UCOS_V308)/uC-CPU/ARM-Cortex-M/ARMv7-M/GNU
C_INCLUDES += -I$(UCOS_V308)/uC-LIB
C_INCLUDES += -I$(UCOS_V308)/uCOS-III/Source
C_INCLUDES += -I$(UCOS_V308)/uCOS-III/Ports/ARM-Cortex-M/ARMv7-M/GNU

C_SOURCES += $(UCOS_V308)/OS_System.c
C_SOURCES += $(UCOS_V308)/uC_BSP/os_bsp.c
C_SOURCES += $(UCOS_V308)/uC_CONFIG/os_app_hooks.c
C_SOURCES += $(UCOS_V308)/uC-CPU/cpu_core.c
C_SOURCES += $(UCOS_V308)/uC-CPU/ARM-Cortex-M/ARMv7-M/cpu_c.c
ASM_SOURCES += $(UCOS_V308)/uC-CPU/ARM-Cortex-M/ARMv7-M/GNU/cpu_a.s
C_SOURCES += $(wildcard $(UCOS_V308)/uC-LIB/*.c)
C_SOURCES += $(wildcard $(UCOS_V308)/uCOS-III/Source/*.c)
C_SOURCES += $(UCOS_V308)/uCOS-III/Ports/ARM-Cortex-M/ARMv7-M/os_cpu_c.c
ASM_SOURCES += $(UCOS_V308)/uCOS-III/Ports/ARM-Cortex-M/ARMv7-M/GNU/os_cpu_a.s

#==============================================================================
# USER CODE
# INCLUDES: Note that the -I is required.
#==============================================================================
C_INCLUDES += -I$(USER_SRC)/Apps
C_INCLUDES += -I$(USER_SRC)/BSP
C_INCLUDES += -I$(USER_SRC)/Libs/Logger
C_INCLUDES += -I$(USER_SRC)/Libs/uShell
C_INCLUDES += -I$(USER_SRC)/Libs/Utils

C_SOURCES += $(wildcard $(USER_SRC)/Apps/*.c)
C_SOURCES += $(wildcard $(USER_SRC)/BSP/*.c)
C_SOURCES += $(wildcard $(USER_SRC)/Libs/Logger/*.c)
C_SOURCES += $(wildcard $(USER_SRC)/Libs/uShell/*.c)
C_SOURCES += $(wildcard $(USER_SRC)/Libs/Utils/*.c)
