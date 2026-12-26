TARGET = PS1CRAFT
TYPE = psxexe

SRCS = main.c ps1craft_survival.c data_loader.c

CPPFLAGS += -I.
CFLAGS += -O2 -Wall -Wextra

include $(PSN00BSDK_PATHS)/libpsn00b/common.mk
