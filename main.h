#ifndef MAIN_H
#define MAIN_H

#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <termios.h>
#include <pigpio.h>
#include <signal.h>
#include <stdlib.h>
#include <stdint.h>

#define UART_DEV	"/dev/serial0"
#define BAUD		115200

typedef struct Message{
	int32_t pot;	//potentiometer
	int32_t light;	//phototransistor
	int32_t therm;	//thermistor
}Message;

int setupUART();

#endif
