#include <stdint.h>

// ============================================================================
// Constants & Configuration
// ============================================================================
constexpr uint8_t  OX_INPUT          = A0;
constexpr uint8_t  OY_INPUT          = A1;
constexpr uint8_t  SW_INPUT          = 3;
constexpr uint8_t  RADIO_TX_PIN      = 6;   // DATA pin to 433MHz transmitter
constexpr uint8_t  RADIO_RX_PIN      = 7;   // Unused in TX mode
constexpr uint8_t  RADIO_PTT_PIN     = 8;   // Unused

constexpr uint16_t RADIO_BAUD_RATE   = 9600;
constexpr uint8_t  ANALOG_SAMPLES    = 5;   // For noise reduction
constexpr uint32_t TX_INTERVAL_MS    = 20;

// ============================================================================
// Data Structures
// ============================================================================

struct JoystickPacket {
  uint16_t x;
  uint16_t y;
  bool     sw;
} __attribute__((packed));  // Prevent padding for reliable transmission

