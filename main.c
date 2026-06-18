#include "main.h"

int isAlive = 1;
Message message;

void handler(int signo){
	isAlive = 0;
}

int main() {
	int gpioInit = gpioInitialise();
	signal(SIGINT, handler);

	if (gpioInit < 0) {
		fprintf(stderr, "gpioInitialise failed\n");
		return -1;
	} else {
		printf("pigpio initialised!\n");
	}

	int uartHandle = serOpen(UART_DEV, BAUD, 0);

	char *msgBuffer = malloc(sizeof(Message));
	while(isAlive){

		if (serDataAvailable(uartHandle) >= sizeof(Message)){
			int n = serRead(uartHandle, (char*)&message, sizeof(Message));

			if(n == sizeof(Message)) {
				printf("pot = %d light = %d therm = %d \n", message.pot, message.light, message.therm);
			}
		}
	}

	free(msgBuffer);
	serClose(uartHandle);
	gpioTerminate();
	printf("byee!\n");
	return 0;
}
