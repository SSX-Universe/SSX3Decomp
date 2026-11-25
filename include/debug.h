#ifndef DEBUG_H
#define DEBUG_H

// EA's C debug output library.
extern "C" {
// Writes a string to one of the print channels.
void PRINT_string(int channel, const char* text);
// printf to print channel 2.
void DEBUG_trace(const char* format, ...);
}

#endif /* DEBUG_H */
