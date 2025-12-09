#ifndef INPUT_H
#define INPUT_H

int read_string(char *buf, int buf_size);
int read_int(const char *prompt, int min, int max, int *out);
#endif