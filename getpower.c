#include "getpower.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>


/* Platform detection                           
   for fuctions that differ on MacOS and Windows. */

#ifdef _WIN32
    #define POPEN  _popen
    #define PCLOSE _pclose
#else
    #define POPEN  popen
    #define PCLOSE pclose
#endif


float get_power(const char *url) {

    /* Buffer to store the shell command (curl request) */
    char command[512];

    /* Buffer to store the HTTP response (JSON text) */
    char buffer[2048];

    /* Initialize result as NAN (Not-A-Number).
       This will be returned if anything fails. */
    float power = NAN;

    /* Build the curl command:
       -s means "silent" (no progress output)
       The URL is inserted safely using snprintf. */
    snprintf(command, sizeof(command), "curl -s \"%s\"", url);

    /* Execute the command and open a pipe to read its output */
    FILE *fp = POPEN(command, "r");

    /* If the pipe could not be opened, return NAN */
    if (!fp) {
        fprintf(stderr, "Failed to run curl\n");
        return NAN;
    }

    /* Read the output from curl into buffer.
       Leave space for null terminator. */
    size_t len = fread(buffer, 1, sizeof(buffer) - 1, fp);

    /* Null-terminate the buffer so it becomes a valid C string */
    buffer[len] = '\0';

    /* Close the pipe */
    PCLOSE(fp);

    /* Look for the substring "power" inside the JSON response */
    char *p = strstr(buffer, "\"power\"");

    if (p) {
        /* Find the ':' after the key */
        p = strchr(p, ':');
        if (p) {
            p++; // move past ':'

            /* skip spaces */
            while (*p == ' ') p++;

            /* skip opening quote if present */
            if (*p == '"') p++;

            /* Convert the number after ':' to float */
            power = strtof(p, NULL);
        }
    }
    
    /* Return extracted value, or NAN if parsing failed */
    return power;
}
