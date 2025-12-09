#include "input.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int read_string(char *buf, int buf_size){
    if (!buf || buf_size <= 0)
     return 0;
    if (!fgets(buf, buf_size, stdin)) 
    return 0;
    size_t n = strlen(buf);
    if (n > 0 && buf[n-1] == '\n') buf[n-1] = '\0';
    return 1;
}
int read_int(const char *prompt, int min, int max, int *out){
    if (!out) return 0;
    char line[128];
    long val;
    char *endp;
    while(1){
        if(prompt){
            printf("%s", prompt);
            fflush(stdout);
        }
        if(!fgets(line, sizeof(line), stdin)) return 0;
        size_t n = strlen(line);
        if (n > 0 && line[n-1] == '\n') line[n-1] = '\0';
        val = strtol(line, &endp, 10);
        if (endp == line || *endp != '\0') {
            printf("Please enter a valid number.\n");
            continue;
        }
        if(val < min || val > max){
            printf("Please enter a number between %d and %d.\n", min, max);
            continue;
        }
        *out = (int)val;
        return 1;
    }
}