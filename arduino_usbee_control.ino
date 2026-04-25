/*
 * Arduino USBee Control Example
 *
 * This sketch demonstrates how to control the USBee AX-Pro
 * via UART using just 2 wires (TX/RX).
 *
 * Hardware Connections:
 *   Arduino Pin 1 (TX)  ->  USBee D0 (RX)
 *   Arduino Pin 0 (RX)  ->  USBee D1 (TX)
 *   Arduino GND         ->  USBee GND
 *
 * Requirements:
 *   - USBee must be loaded with uart_control.ihx firmware
 *   - USBee gets power from USB (can be power-only, no data)
 *   - Arduino Serial Monitor at 115200 baud
 *
 * Author: Generated for USBee AX-Pro
 * Date: January 20, 2026
 */

// If using Software Serial on different pins:
// #include <SoftwareSerial.h>
// SoftwareSerial usbee(2, 3); // RX=2, TX=3

void setup() {
  // USB Serial for debugging
  Serial.begin(115200);
  while (!Serial) delay(10);

  Serial.println("Arduino USBee Control");
  Serial.println("======================");

  // UART to USBee (use hardware serial)
  Serial1.begin(115200);
  // If using SoftwareSerial: usbee.begin(115200);

  delay(500);

  // Wait for USBee startup message
  Serial.println("\nWaiting for USBee...");
  delay(1000);

  // Read any startup messages
  while (Serial1.available()) {
    char c = Serial1.read();
    Serial.print(c);
  }

  Serial.println("\n\nReady! Type commands in Serial Monitor:");
  Serial.println("  H - All pins HIGH");
  Serial.println("  L - All pins LOW");
  Serial.println("  R - Read GPIO state");
  Serial.println("  T - Toggle all");
  Serial.println("  0-7 - Toggle individual pin");
  Serial.println("  S - Get status");
  Serial.println("  ? - Help");
  Serial.println("  D - Demo sequence");
}

void loop() {
  // Forward commands from Serial Monitor to USBee
  if (Serial.available()) {
    char cmd = Serial.read();

    if (cmd == 'D' || cmd == 'd') {
      // Demo sequence
      runDemo();
    } else {
      // Send command to USBee
      Serial1.write(cmd);
      Serial.print("Sent: ");
      Serial.println(cmd);
    }
  }

  // Forward responses from USBee to Serial Monitor
  if (Serial1.available()) {
    char c = Serial1.read();
    Serial.print(c);
  }
}

void runDemo() {
  Serial.println("\n=== Running Demo Sequence ===");

  // Test 1: All HIGH
  Serial.println("Test 1: All pins HIGH");
  sendCommand('H');
  delay(1000);

  // Test 2: All LOW
  Serial.println("Test 2: All pins LOW");
  sendCommand('L');
  delay(1000);

  // Test 3: Toggle each pin individually
  Serial.println("Test 3: Toggle pins 0-7");
  for (int i = 0; i < 8; i++) {
    Serial.print("  Toggle D");
    Serial.println(i);
    sendCommand('0' + i);
    delay(300);
  }

  // Test 4: Read state
  Serial.println("Test 4: Read GPIO state");
  sendCommand('R');
  delay(500);

  // Test 5: Toggle all
  Serial.println("Test 5: Toggle all 3 times");
  for (int i = 0; i < 3; i++) {
    sendCommand('T');
    delay(500);
  }

  // Test 6: Status
  Serial.println("Test 6: Get status");
  sendCommand('S');
  delay(500);

  // Test 7: Binary counter
  Serial.println("Test 7: Binary counter 0-15");
  sendCommand('L');  // Start at 0
  delay(500);

  for (int count = 0; count < 16; count++) {
    // Build binary pattern by toggling pins
    for (int bit = 0; bit < 4; bit++) {
      if (count & (1 << bit)) {
        sendCommand('0' + bit);  // Toggle pin on
      }
    }
    Serial.print("  Count: ");
    Serial.println(count, BIN);
    delay(500);

    // Reset for next iteration
    sendCommand('L');
    delay(100);
  }

  Serial.println("=== Demo Complete ===\n");
}

void sendCommand(char cmd) {
  Serial1.write(cmd);

  // Wait for and display response
  delay(50);
  while (Serial1.available()) {
    char c = Serial1.read();
    Serial.print(c);
  }
}

/*
 * Example Output:
 *
 * Arduino USBee Control
 * ======================
 *
 * Waiting for USBee...
 * USBee UART Control Ready
 * Baud: 115200
 * Send ? for help
 * >
 *
 * Ready! Type commands in Serial Monitor:
 *   H - All pins HIGH
 *   L - All pins LOW
 *   ...
 *
 * Sent: H
 * H
 * OK: All HIGH
 * >
 *
 * Sent: R
 * R
 * 0xFF
 * >
 */

/*
 * Advanced Example: WiFi-Enabled Logic Analyzer
 *
 * If using ESP32 instead of Arduino:
 */

#ifdef ESP32_EXAMPLE

#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "your_wifi_ssid";
const char* password = "your_wifi_password";

WebServer server(80);

void setup() {
  Serial.begin(115200);   // Debug
  Serial2.begin(115200);  // USBee UART (TX=17, RX=16)

  // Connect to WiFi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  // Web interface routes
  server.on("/", handleRoot);
  server.on("/high", []() {
    Serial2.write('H');
    server.send(200, "text/plain", "All HIGH");
  });
  server.on("/low", []() {
    Serial2.write('L');
    server.send(200, "text/plain", "All LOW");
  });
  server.on("/read", []() {
    Serial2.write('R');
    delay(50);
    String response = "";
    while (Serial2.available()) {
      response += (char)Serial2.read();
    }
    server.send(200, "text/plain", response);
  });

  server.begin();
  Serial.println("Web server started");
}

void loop() {
  server.handleClient();
}

void handleRoot() {
  String html = "<html><body>";
  html += "<h1>USBee Control</h1>";
  html += "<button onclick=\"fetch('/high')\">All HIGH</button><br>";
  html += "<button onclick=\"fetch('/low')\">All LOW</button><br>";
  html += "<button onclick=\"fetch('/read').then(r=>r.text()).then(alert)\">Read</button>";
  html += "</body></html>";
  server.send(200, "text/html", html);
}

#endif // ESP32_EXAMPLE

/*
 * Raspberry Pi Python Example:
 *
 * import serial
 * import time
 *
 * # Open UART connection
 * uart = serial.Serial('/dev/ttyUSB0', 115200, timeout=1)
 * time.sleep(2)
 *
 * # Send command
 * uart.write(b'H')
 * response = uart.readline().decode()
 * print(f"Response: {response}")
 *
 * # Read GPIO
 * uart.write(b'R')
 * state = uart.readline().decode()
 * print(f"GPIO State: {state}")
 *
 * uart.close()
 */
