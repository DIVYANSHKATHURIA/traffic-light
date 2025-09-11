#include <pic.h>

// Define a simple delay using nested loops
void wait(void) {
    unsigned char l1, l2;
    l1 = 5;
    while (l1--) {
        l2 = 0;
        do {
            // waste time
        } while (++l2 != 0);
    }
}

// Traffic light state mask lookup
unsigned char getmask(unsigned char state) {
    if (state == 0) return 0x41; // Green and Red
    if (state == 1) return 0x23; // Amber and Red/Amber
    if (state == 2) return 0x14; // Red and Green
    return 0x32;                 // Red/Amber and Amber
}

void main(void) {
    unsigned char state = 0;

    // Set all pins of PORTA and PORTB as output
    TRISA = 0x00;
    TRISB = 0x00;

    // Initialize PORTs
    PORTA = 0x00;
    PORTB = 0x00;

    while (1) {
        PORTB = getmask(state);  // Output the current light pattern
        state++;                 // Go to next state
        if (state > 3) {
            state = 0;           // Wrap around after 3
        }
        wait();                  // Delay between state changes
    }
}
