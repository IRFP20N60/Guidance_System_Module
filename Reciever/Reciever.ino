#include <Arduino.h>
#include <SPI.h>
#include "Servo/src/Servo.h"
#include "Servo/src/Servo.cpp"
#include "RadioHead/RH_ASK.h"
#include "Configs.h"

// ============================================================================
// Global Objects
// ============================================================================

Servo servoX;
Servo servoY;
RH_ASK radio(RADIO_BAUD_RATE, RADIO_RX_PIN, RADIO_TX_PIN, RADIO_PTT_PIN);

JoystickData currentData{512, 512, false};
JoystickData lastValidData{0, 0, false};

uint8_t targetAngleX = SERVO_CENTER;
uint8_t targetAngleY = SERVO_CENTER;
uint8_t currentAngleX = SERVO_CENTER;
uint8_t currentAngleY = SERVO_CENTER;

unsigned long lastServoUpdate = 0;

// ============================================================================
// Helper Functions
// ============================================================================

static inline uint8_t mapJoystickToAngle(uint16_t value, bool invert = false) {
  int16_t raw = invert 
    ? map(value, JOYSTICK_MAX, JOYSTICK_MIN, -ANGLE_OFFSET, ANGLE_OFFSET)
    : map(value, JOYSTICK_MIN, JOYSTICK_MAX, -ANGLE_OFFSET, ANGLE_OFFSET);
  return constrain(SERVO_CENTER + raw, SERVO_MIN_ANGLE, SERVO_MAX_ANGLE);
}

static void updateTargetAngles() {
  targetAngleX = mapJoystickToAngle(currentData.y, true);  // Y inverted for natural motion
  targetAngleY = mapJoystickToAngle(currentData.x, false);
}

static uint8_t smoothStep(uint8_t current, uint8_t target) {
  int16_t error = target - current;
  
  if (abs(error) <= DEADBAND_DEGREES) {
    return target;  // Snap to target within deadband
  }

  float step = error * SMOOTHING_FACTOR;
  step = constrain(step, -MAX_STEP_PER_UPDATE, MAX_STEP_PER_UPDATE);
  
  // Ensure minimal movement when close to target
  if (abs(step) < 1.0f) step = (error > 0) ? 1.0f : -1.0f;

  int16_t next = current + static_cast<int16_t>(step);
  return constrain(next, SERVO_MIN_ANGLE, SERVO_MAX_ANGLE);
}

// ============================================================================
// Setup & Main Loop
// ============================================================================

void setup() {
  Serial.begin(115200);
  while (!Serial);  // Wait for serial monitor (optional)

  servoX.attach(SERVO_X);
  servoY.attach(SERVO_Y);

  if (!radio.init()) {
    Serial.println("[ERROR] Radio initialization failed");
    pinMode(LED_BUILTIN, OUTPUT);
    while (true) {
      digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
      delay(100);
    }
  }

  Serial.println("[INFO] System initialized");
}

void loop() {
  // --- Radio reception ---
  uint8_t buf[sizeof(JoystickData)];
  uint8_t len = sizeof(buf);

  if (radio.recv(buf, &len) && len == (sizeof(JoystickData) - 1)) {
    memcpy(&currentData, buf, sizeof(JoystickData));
    
    if (memcmp(&currentData, &lastValidData, sizeof(JoystickData)) != 0) {
      updateTargetAngles();
      lastValidData = currentData;

      #ifdef DEBUG
        Serial.print("Tgt X/Y: ");
        Serial.print(targetAngleX);
        Serial.print(" / ");
        Serial.println(targetAngleY);
      #endif
    }
  }

  // --- Servo smoothing ---
  unsigned long now = millis();
  if (now - lastServoUpdate >= SERVO_UPDATE_INTERVAL_MS) {
    lastServoUpdate = now;

    currentAngleX = smoothStep(currentAngleX, targetAngleX);
    currentAngleY = smoothStep(currentAngleY, targetAngleY);

    servoX.write(currentAngleX);
    servoY.write(currentAngleY);
  }
}