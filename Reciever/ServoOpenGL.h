#ifndef SERVO_OPENGL_H
#define SERVO_OPENGL_H

#include <Servo.h>

class ServoOpenGL {
private:
    Servo servo;
    uint8_t pin;
    float currentAngle;      // текущий угол (градусы)
    float targetAngle;       // целевой угол (градусы)
    float maxSpeed;          // макс. скорость, град/с
    float acceleration;      // ускорение, град/с^2
    float currentSpeed;      // текущая скорость, град/с
    unsigned long lastUpdate; // время последнего обновления (мс)
    bool isMovingFlag;       // ФЛАГ ДВИЖЕНИЯ (исправлено: не конфликтует с методом isMoving())

    // Вспомогательная функция ограничения значения
    float clamp(float value, float minVal, float maxVal) {
        return value < minVal ? minVal : (value > maxVal ? maxVal : value);
    }

public:
    // Конструктор: указываем пин сервопривода
    ServoOpenGL(uint8_t servoPin) 
        : pin(servoPin), currentAngle(90.0f), targetAngle(90.0f), 
          maxSpeed(60.0f), acceleration(120.0f), currentSpeed(0.0f), 
          lastUpdate(0), isMovingFlag(false) {}

    // Подключить сервопривод к пину
    void attach() {
        servo.attach(pin);
        servo.write((int)currentAngle);
        lastUpdate = millis();
    }

    // Отключить сервопривод
    void detach() {
        servo.detach();
    }

    // Установить целевой угол (0..180)
    void setTarget(float angle) {
        targetAngle = clamp(angle, 0.0f, 180.0f);
        isMovingFlag = true;
        lastUpdate = millis();
    }

    // Проверить, движется ли серво
    bool isMoving() const {
        return isMovingFlag;
    }

    // Настроить максимальную скорость (град/с)
    void setMaxSpeed(float degPerSec) {
        maxSpeed = abs(degPerSec);
    }

    // Настроить ускорение (град/с^2). Меньше = плавнее
    void setAcceleration(float degPerSec2) {
        acceleration = abs(degPerSec2);
    }

    // Обновить состояние (вызывать в loop() как можно чаще)
    void update() {
        if (!isMovingFlag) return;

        unsigned long now = millis();
        float dt = (now - lastUpdate) * 0.001f; // ms → s
        lastUpdate = now;
        if (dt < 0.001f) return;

        float error = targetAngle - currentAngle;
        float distance = fabsf(error);
        float direction = (error >= 0) ? 1.0f : -1.0f;

        // Достигли цели
        if (distance < 0.1f) {
            currentAngle = targetAngle;
            currentSpeed = 0.0f;
            servo.write((int)clamp(currentAngle, 0.0f, 180.0f));
            isMovingFlag = false;
            return;
        }

        // Макс. скорость для плавной остановки на оставшемся расстоянии
        float v_max_stop = sqrtf(2.0f * acceleration * distance);
        float desiredSpeed = direction * fminf(maxSpeed, v_max_stop);

        // Плавное изменение скорости с учётом ускорения
        float speedDelta = acceleration * dt;
        if (fabsf(desiredSpeed - currentSpeed) < speedDelta) {
            currentSpeed = desiredSpeed;
        } else {
            currentSpeed += speedDelta * ((desiredSpeed > currentSpeed) ? 1.0f : -1.0f);
            currentSpeed = clamp(currentSpeed, -maxSpeed, maxSpeed);
        }

        // Изменение угла за шаг
        float angleStep = currentSpeed * dt;
        if (fabsf(angleStep) > distance) {
            currentAngle = targetAngle;
            currentSpeed = 0.0f;
            isMovingFlag = false;
        } else {
            currentAngle += angleStep;
        }

        servo.write((int)clamp(currentAngle, 0.0f, 180.0f));
    }

    // Получить текущий угол
    float getCurrentAngle() const { return currentAngle; }

    // Получить целевой угол
    float getTargetAngle() const { return targetAngle; }
};

#endif