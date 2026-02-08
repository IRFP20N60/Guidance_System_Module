#include <stdint.h>

// ============================================================================
// Constants & Configuration
// ============================================================================

constexpr uint8_t SERVO_UPDATE_INTERVAL_MS = 15;
constexpr uint8_t MAX_STEP_PER_UPDATE      = 50;
constexpr uint8_t DEADBAND_DEGREES         = 2;
constexpr float   SMOOTHING_FACTOR         = 0.35f;  // 0.1..0.5 for responsiveness
constexpr uint8_t SERVO_MIN_ANGLE          = 0;
constexpr uint8_t SERVO_MAX_ANGLE          = 180;
constexpr uint8_t SERVO_CENTER             = 90;
constexpr int16_t JOYSTICK_MIN             = 0;
constexpr int16_t JOYSTICK_MAX             = 1023;
constexpr int16_t ANGLE_OFFSET             = 45;     // ±45° from center

// Radio configuration (must match transmitter)
constexpr uint16_t RADIO_BAUD_RATE = 9600;
constexpr uint8_t  RADIO_RX_PIN    = D5;   // DATA pin of 433MHz receiver
constexpr uint8_t  RADIO_TX_PIN    = -1;   // Not used in RX mode
constexpr uint8_t  RADIO_PTT_PIN   = 255;  // Disabled
constexpr uint8_t  SERVO_X = D2;
constexpr uint8_t  SERVO_Y = D3;

// ============================================================================
// Data Structures
// ============================================================================

struct JoystickData {
  uint16_t x;
  uint16_t y;
  bool     sw;
};