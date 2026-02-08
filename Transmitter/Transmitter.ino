#include <Arduino.h>
#include <SPI.h>  // Required by RadioHead even in TX-only mode
#include "RadioHead/RH_ASK.h"
#include "Configs.h"

// ============================================================================
// Global Objects
// ============================================================================

RH_ASK radio(RADIO_BAUD_RATE, RADIO_RX_PIN, RADIO_TX_PIN, RADIO_PTT_PIN);
JoystickPacket txPacket{};

// ============================================================================
// Helper Functions
// ============================================================================

static uint16_t readSmoothedAnalog(uint8_t pin) {
  uint32_t sum = 0;
  for (uint8_t i = 0; i < ANALOG_SAMPLES; ++i) {
    sum += analogRead(pin);
    delayMicroseconds(100);  // Small delay between samples for stability
  }
  return static_cast<uint16_t>(sum / ANALOG_SAMPLES);
}

static void blinkLedError() {
  pinMode(LED_BUILTIN, OUTPUT);
  while (true) {
    digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
    delay(100);
  }
}

// ============================================================================
// Setup & Main Loop
// ============================================================================

void setup() {
  pinMode(OX_INPUT, INPUT);
  pinMode(OY_INPUT, INPUT);
  pinMode(SW_INPUT, INPUT_PULLUP);
  pinMode(LED_BUILTIN, OUTPUT);

  if (!radio.init()) {
    Serial.begin(115200);
    Serial.println("[ERROR] Radio initialization failed");
    blinkLedError();  // Never returns
  }

  digitalWrite(LED_BUILTIN, LOW);
}

void loop() {
  static uint32_t lastTxTime = 0;
  const uint32_t now = millis();

  if (now - lastTxTime >= TX_INTERVAL_MS) {
    // Read inputs
    txPacket.x  = readSmoothedAnalog(OX_INPUT);
    txPacket.y  = readSmoothedAnalog(OY_INPUT);
    txPacket.sw = !digitalRead(SW_INPUT);  // Active-low button

    // Transmit
    digitalWrite(LED_BUILTIN, HIGH);
    radio.send(reinterpret_cast<uint8_t*>(&txPacket), sizeof(txPacket));
    radio.waitPacketSent();
    digitalWrite(LED_BUILTIN, LOW);

    lastTxTime = now;

    #ifdef DEBUG
      Serial.print("TX: ");
      Serial.print(txPacket.x);
      Serial.print(", ");
      Serial.print(txPacket.y);
      Serial.print(", ");
      Serial.println(txPacket.sw ? "PRESSED" : "RELEASED");
    #endif
  }
}