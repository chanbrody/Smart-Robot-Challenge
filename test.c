#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "getpower.h"
/* Some code depends on whether compilation is on Windows or Mac. */
#ifdef _WIN32
    #include "win_serial_comm.h"
#else
    #include "mac_serial_comm.h"
#endif

/* Students should enter the URL of their robot in here. */
/* The name esp_dev1 is different for every robot.       */
/* Please check your robot to find the correct name.     */
#define POWER_API_URL "https://iot-pe.ewi.tudelft.nl/ip2/api_power_latest.php?device_name=esp_dev1"

/* -------------------------------------------------------- */
/* Students define the comports of their XBEE module and    */
/* the USB connection to the inverters here.                */
/* COMx on Windows, "/dev/cu.usbserial-xxxxxxxx" on MacOSX. */
/* In the MacOSX terminal, run "ls /dev/tty.*"              */
/* to find the serial ports of the connected devices.       */
/* When you e.g. see /dev/tty.usbserial-A600ezUL, you have  */
/* to use "/dev/cu.usbserial-A600ezUL"                      */
/* -------------------------------------------------------- */
#ifdef _WIN32
    #define COMPORT_XBEE "COM5"                        /* XBEE     */
    #define COMPORT_INV "COM8"                         /* inverter */
#else
    #define COMPORT_XBEE "/dev/cu.usbserial-A600ezUL"  /* XBEE     */
    #define COMPORT_INV "/dev/cu.usbserial-TI953XYR1"  /* inverter */
#endif

void testXBEE()
{
   char byteBuffer[BUFSIZ + 1];;

#ifdef _WIN32
    HANDLE hserial = openPortWin(COMPORT_XBEE);
#else
    int fd = openPortMac(COMPORT_XBEE);
#endif

    while ( 1 ) {
        gets(byteBuffer);

        if (byteBuffer[0] == 'q') // end the loop by typing 'q'
            break;

        for (int i = 0; byteBuffer[i] != '\0'; i++) {
#ifdef _WIN32
            writeByteWin(hserial, byteBuffer[i]);
            readByteWin(hserial, &byteBuffer[i]);
#else
            writeByteMac(fd, byteBuffer[i]);
            readByteMac(fd, &byteBuffer[i]);
#endif
        }
    }
   
#ifdef _WIN32
    closePortWin (hserial);
#else
    closePortMac (fd);
#endif
}

void testINV()
{
    float power;
    int frequency;

#ifdef _WIN32
    HANDLE hserial = openPortWin(COMPORT_INV);
#else
    int fd = openPortMac(COMPORT_INV);
#endif
    
    for (frequency = 94000; frequency <= 96000; frequency += 100) {

#ifdef _WIN32
        if (SendFrequencyWin(hserial, frequency))
#else
        if (SendFrequencyMac(fd, frequency))
#endif
            fprintf (stderr, "Error on sendfrequency\n");
        power = get_power(POWER_API_URL);
        printf("frequency = %d, power = %f\n", frequency, power);
    }

#ifdef _WIN32
    closePortWin (hserial);
#else
    closePortMac (fd);
#endif
}

int main(){
    //testXBEE();
    //testINV();

    commInit("COM3");          // open once
    char a = 0x00;
    sendByte(a);             // send

    /*if (hasUpdate()) {         // check for incoming
        char b = getByte();
        printf("Got: %c\n", b);
    }*/

    commClose();               // close when done

    return 0;
}
