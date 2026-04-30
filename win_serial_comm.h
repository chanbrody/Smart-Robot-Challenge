#ifndef WIN_SERIAL_COMM_H
#define WIN_SERIAL_COMM_H

#include <windows.h>
#include <stdio.h>

/* -------------------------------------- */
/* Configuration                          */
/* -------------------------------------- */
#define BAUDRATE CBR_9600   // Change if needed


/* -------------------------------------- */
/* Function Prototypes                    */
/* -------------------------------------- */

/* Initialize serial communication (Windows) */
void initSioWin(HANDLE hSerial);

/* Open serial port by name (Windows) */
HANDLE openPortWin(const char* portName);

/* Write a single byte to serial port */
int writeByteWin(HANDLE hSerial, char byte);

/* Read a single byte from serial port */
int readByteWin(HANDLE hSerial, char *byte);

/* Close serial port (Windows) */
void closePortWin(HANDLE hSerial);

/* Send command and receive response */
int SendAndReceive(const char* portName, char cmd);

/* Send frequency command to device */
int SendFrequencyWin(HANDLE hSerial, int freq);

#endif /* WIN_SERIAL_COMM_H */

/* Global handle - opened once in main */
extern HANDLE gSerial;

/* Open the connection once at startup */
void commInit(const char* portName);
void commClose();

/* Send one byte */
void sendByte(char byte);

/* Check if a new byte arrived (returns 1 or 0) */
int hasUpdate();

/* Get the received byte */
char getByte();