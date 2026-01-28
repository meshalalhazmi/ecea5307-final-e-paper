CC ?= $(TARGET_CC)
CFLAGS ?= -O2 -Wall -Wextra -std=c11
CFLAGS += -DRPI -DUSE_DEV_LIB
CPPFLAGS ?= -Iinclude
LDFLAGS ?=

THIRD_PARTY_DIR = third_party/waveshare_e_paper/RaspberryPi_JetsonNano/c/lib

CPPFLAGS += -I$(THIRD_PARTY_DIR)/Config \
	-I$(THIRD_PARTY_DIR)/e-Paper \
	-I$(THIRD_PARTY_DIR)/GUI \
	-I$(THIRD_PARTY_DIR)/Fonts

LDFLAGS += -lgpiod

BIN = clock_epaper_app
SRCS = \
	src/main.c \
	src/epd_backend_waveshare.c \
	$(THIRD_PARTY_DIR)/Config/DEV_Config.c \
	$(THIRD_PARTY_DIR)/Config/dev_hardware_SPI.c \
	$(THIRD_PARTY_DIR)/Config/RPI_gpiod.c \
	$(THIRD_PARTY_DIR)/GUI/GUI_Paint.c \
	$(THIRD_PARTY_DIR)/Fonts/font24.c \
	$(THIRD_PARTY_DIR)/e-Paper/EPD_4in2_V2.c

OBJS = $(SRCS:.c=.o)

all: $(BIN)

$(BIN): $(OBJS)
	$(CC) $(CFLAGS) $(CPPFLAGS) -o $@ $^ $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

clean:
	rm -f $(BIN) $(OBJS)

.PHONY: all clean
