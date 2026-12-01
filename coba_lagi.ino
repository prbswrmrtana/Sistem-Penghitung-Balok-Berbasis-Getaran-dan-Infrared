#include <M5Unified.h>
#include <math.h>

// PARAMETER
const float VIBRATION_THRESHOLD = 0.35;
const unsigned long COOLDOWN_TIME = 180;

int vibrationCount = 0;

unsigned long lastTrigger = 0;

bool vibrationActive = false;

float filteredMagnitude = 0;

void setup() {

    auto cfg = M5.config();
    M5.begin(cfg);

    M5.Display.setRotation(1);

    M5.Display.setTextColor(GREEN, BLACK);

    M5.Display.setTextDatum(middle_center);

    M5.Display.setTextSize(2);

    Serial.begin(115200);

    M5.Display.drawString(
        "Vibration Count:",
        M5.Display.width()/2,
        30
    );

    updateDisplay();
}

void updateDisplay() {

    M5.Display.fillRect(
        0,
        50,
        M5.Display.width(),
        40,
        BLACK
    );

    M5.Display.drawNumber(
        vibrationCount,
        M5.Display.width()/2,
        70
    );
}

void loop() {

    M5.update();

    // RESET BUTTON
    if (M5.BtnA.wasPressed()) {

        vibrationCount = 0;

        updateDisplay();

        Serial.println("RESET");
    }

    // UPDATE IMU
    if (M5.Imu.update()) {

        auto data = M5.Imu.getImuData();

        float magnitude =
            sqrt(
                data.accel.x * data.accel.x +
                data.accel.y * data.accel.y +
                data.accel.z * data.accel.z
            );

        // Hilangkan gravitasi bumi
        float dynamicAccel = abs(magnitude - 1.0);

        // FILTER
        filteredMagnitude =
            0.8 * filteredMagnitude +
            0.2 * dynamicAccel;

        // DETEKSI
        if (!vibrationActive &&
            filteredMagnitude > VIBRATION_THRESHOLD &&
            millis() - lastTrigger > COOLDOWN_TIME) {

            vibrationActive = true;

            vibrationCount++;

            lastTrigger = millis();

            updateDisplay();

            Serial.printf(
                "COUNT: %d | MAG: %.2f\n",
                vibrationCount,
                filteredMagnitude
            );
        }

        // RESET STATE
        if (vibrationActive &&
            filteredMagnitude < (VIBRATION_THRESHOLD * 0.5)) {

            vibrationActive = false;
        }
    }

    delay(2);
}