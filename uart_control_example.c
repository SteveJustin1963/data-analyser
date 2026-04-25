/*
 * FX2LP UART Control Firmware
 *
 * This firmware allows you to control the USBee AX-Pro via UART
 * using just 2 wires (TX/RX) without needing USB data connection.
 *
 * Connections:
 *   D0 (PB0) = UART RX (receive commands)
 *   D1 (PB1) = UART TX (send responses)
 *   D2-D7    = Available for your application
 *   GND      = Common ground
 *
 * Commands:
 *   'H' - Set all GPIO high (0xFF)
 *   'L' - Set all GPIO low (0x00)
 *   'R' - Read current GPIO state
 *   'T' - Toggle all GPIO
 *   '0'-'7' - Toggle individual pin (D0-D7)
 *   'S' - Get status
 *
 * Usage:
 *   1. Compile this firmware
 *   2. Load via USB: sudo fxload -t fx2lp -D /dev/bus/usb/002/017 -I uart_control.ihx
 *   3. Connect Arduino/ESP32 TX to D0, RX to D1
 *   4. Send commands via UART at 115200 baud
 *
 * Author: Generated for USBee AX-Pro
 * Date: January 20, 2026
 */

#include <fx2regs.h>
#include <fx2macros.h>
#include <delay.h>
#include <serial.h>

// UART configuration
#define BAUD_RATE 115200

// GPIO state
volatile unsigned char gpio_state = 0x00;

// Simple UART functions (implement these based on fx2lib)
void uart_init(unsigned long baudrate) {
    // Configure Timer 1 for baud rate generation
    // Configure UART on pins (bit-banged or hardware)
    // This is simplified - use fx2lib serial functions

    // For bit-banged UART on PB0/PB1:
    // PB0 = RX (input)
    // PB1 = TX (output)
    OEB &= ~0x01;  // PB0 input (RX)
    OEB |= 0x02;   // PB1 output (TX)
    IOB |= 0x02;   // TX idle high
}

void uart_putchar(char c) {
    // Send one character via TX (PB1)
    // Bit-bang at configured baud rate
    unsigned char bit;

    // Start bit (low)
    IOB &= ~0x02;
    DELAY_US(1000000 / BAUD_RATE);

    // Data bits (LSB first)
    for (bit = 0; bit < 8; bit++) {
        if (c & (1 << bit)) {
            IOB |= 0x02;  // High
        } else {
            IOB &= ~0x02; // Low
        }
        DELAY_US(1000000 / BAUD_RATE);
    }

    // Stop bit (high)
    IOB |= 0x02;
    DELAY_US(1000000 / BAUD_RATE);
}

void uart_puts(const char *str) {
    while (*str) {
        uart_putchar(*str++);
    }
}

char uart_getchar(void) {
    // Receive one character via RX (PB0)
    // Wait for start bit, then read 8 data bits
    unsigned char c = 0;
    unsigned char bit;

    // Wait for start bit (high to low transition)
    while (IOB & 0x01);  // Wait for low
    DELAY_US(1000000 / BAUD_RATE / 2); // Wait to middle of start bit

    // Read 8 data bits
    for (bit = 0; bit < 8; bit++) {
        DELAY_US(1000000 / BAUD_RATE);
        if (IOB & 0x01) {
            c |= (1 << bit);
        }
    }

    // Wait for stop bit
    DELAY_US(1000000 / BAUD_RATE);

    return c;
}

unsigned char uart_available(void) {
    // Check if start bit is present (RX low)
    return !(IOB & 0x01);
}

// Command processing
void process_command(char cmd) {
    unsigned char pin;

    switch (cmd) {
        case 'H':  // Set all high
            gpio_state = 0xFF;
            IOB = gpio_state;
            uart_puts("OK: All HIGH\n");
            break;

        case 'L':  // Set all low
            gpio_state = 0x00;
            IOB = gpio_state;
            uart_puts("OK: All LOW\n");
            break;

        case 'R':  // Read GPIO
            gpio_state = IOB;
            uart_putchar('0');
            uart_putchar('x');
            // Send hex value
            uart_putchar((gpio_state >> 4) < 10 ?
                        (gpio_state >> 4) + '0' :
                        (gpio_state >> 4) - 10 + 'A');
            uart_putchar((gpio_state & 0x0F) < 10 ?
                        (gpio_state & 0x0F) + '0' :
                        (gpio_state & 0x0F) - 10 + 'A');
            uart_putchar('\n');
            break;

        case 'T':  // Toggle all
            gpio_state = ~gpio_state;
            IOB = gpio_state;
            uart_puts("OK: Toggled\n");
            break;

        case '0':  // Toggle D0
        case '1':  // Toggle D1
        case '2':  // Toggle D2
        case '3':  // Toggle D3
        case '4':  // Toggle D4
        case '5':  // Toggle D5
        case '6':  // Toggle D6
        case '7':  // Toggle D7
            pin = cmd - '0';
            gpio_state ^= (1 << pin);
            IOB = gpio_state;
            uart_puts("OK: D");
            uart_putchar(cmd);
            uart_puts(" toggled\n");
            break;

        case 'S':  // Status
            uart_puts("USBee UART Control v1.0\n");
            uart_puts("GPIO: 0x");
            uart_putchar((gpio_state >> 4) < 10 ?
                        (gpio_state >> 4) + '0' :
                        (gpio_state >> 4) - 10 + 'A');
            uart_putchar((gpio_state & 0x0F) < 10 ?
                        (gpio_state & 0x0F) + '0' :
                        (gpio_state & 0x0F) - 10 + 'A');
            uart_putchar('\n');
            break;

        case '?':  // Help
            uart_puts("Commands:\n");
            uart_puts("  H - All HIGH\n");
            uart_puts("  L - All LOW\n");
            uart_puts("  R - Read GPIO\n");
            uart_puts("  T - Toggle all\n");
            uart_puts("  0-7 - Toggle pin\n");
            uart_puts("  S - Status\n");
            uart_puts("  ? - Help\n");
            break;

        default:
            uart_puts("ERR: Unknown command\n");
            break;
    }
}

// Main program
void main(void) {
    char cmd;

    // Initialize UART
    uart_init(BAUD_RATE);

    // Configure GPIO (D2-D7 as outputs, D0/D1 for UART)
    OEB = 0xFC;  // PB7-PB2 outputs, PB1 (TX) output, PB0 (RX) input
    IOB = 0x00;  // Initial state: all low
    gpio_state = 0x00;

    // Send startup message
    DELAY_MS(100);
    uart_puts("\n\nUSBee UART Control Ready\n");
    uart_puts("Baud: 115200\n");
    uart_puts("Send ? for help\n");
    uart_puts("> ");

    // Main loop
    while (1) {
        // Check for incoming commands
        if (uart_available()) {
            cmd = uart_getchar();

            // Echo command
            uart_putchar(cmd);
            uart_putchar('\n');

            // Process command
            process_command(cmd);

            // Prompt
            uart_puts("> ");
        }

        // Small delay to prevent busy-waiting
        DELAY_MS(1);
    }
}

/*
 * Compilation:
 *
 * sdcc -mmcs51 -I/path/to/fx2lib/include uart_control.c /path/to/fx2lib/lib/fx2.lib
 *
 * This generates uart_control.ihx
 *
 * Loading:
 *
 * sudo fxload -t fx2lp -D /dev/bus/usb/002/017 -I uart_control.ihx
 *
 * Testing with Arduino:
 *
 * Connect:
 *   Arduino TX (Pin 1) -> USBee D0 (RX)
 *   Arduino RX (Pin 0) -> USBee D1 (TX)
 *   Arduino GND -> USBee GND
 *
 * Arduino code:
 *   Serial.begin(115200);
 *   Serial.write('H');  // Set all high
 *   delay(1000);
 *   Serial.write('L');  // Set all low
 *
 * Testing with PC Serial Terminal:
 *
 * Use USB-to-serial adapter:
 *   Adapter TX -> USBee D0
 *   Adapter RX -> USBee D1
 *   Adapter GND -> USBee GND
 *
 * Open terminal:
 *   screen /dev/ttyUSB0 115200
 *   or
 *   minicom -D /dev/ttyUSB0 -b 115200
 *
 * Then type commands: H, L, R, T, 0-7, S, ?
 */
