
#include <cmath>
#include <cstdint>

void animateCurrents() {
    constexpr int W = 16;
    constexpr int H = 16;
    constexpr uint32_t frameTime = 1000000UL / 70;

    constexpr float TAU = PI * 2.0f;

    static uint32_t lastFrame = 0;
    static uint32_t startTime = 0;
    static bool initialized = false;

    const auto hsv = [](float h, float s, float v) -> Matrix::Color {
        h = fmodf(h, 360.0f);
        if(h < 0) h += 360.0f;

        const float c = v * s;
        const float x = c * (1.0f - fabsf(fmodf(h / 60.0f, 2.0f) - 1.0f));
        const float m = v - c;

        float r{}, g{}, b{};

        if(h < 60)       r = c, g = x;
        else if(h < 120) r = x, g = c;
        else if(h < 180) g = c, b = x;
        else if(h < 240) g = x, b = c;
        else if(h < 300) r = x, b = c;
        else             r = c, b = x;

        return {
            .r = static_cast<uint8_t>((r + m) * 255),
            .g = static_cast<uint8_t>((g + m) * 255),
            .b = static_cast<uint8_t>((b + m) * 255)
        };
    };

    const uint32_t now = micros();

    if(!initialized) {
        initialized = true;
        startTime = now;
        lastFrame = now;
    }

    if(now - lastFrame < frameTime)
        return;

    lastFrame = now;

    const float t = (now - startTime) / 1000000.0f;

    for(int y = 0; y < H; ++y) {
        for(int x = 0; x < W; ++x) {

            const float fx = static_cast<float>(x);
            const float fy = static_cast<float>(y);

            // Main flowing wave
            const float wave1 =
                sinf(fx * 0.38f - t * 1.2f) * 1.8f;

            // Secondary distortion
            const float wave2 =
                sinf(fx * 0.75f + fy * 0.22f - t * 0.7f) * 0.65f;

            // Interference
            const float wave3 =
                sinf(fx * 0.16f - fy * 0.35f + t * 0.45f) * 0.5f;

            const float phase =
                fy * 0.85f + wave1 + wave2 + wave3;

            // Brightness of each wave ridge
            const float ridge =
                1.0f - fabsf(sinf(phase * TAU));

            const float intensity =
                ridge * ridge * ridge * ridge;

            // Slowly shifting color palette
            const float hue =
                185.0f +
                110.0f * (0.5f + 0.5f * sinf(fx * 0.17f + t * 0.25f));

            const float brightness =
                0.015f + intensity * 0.95f;

            matrix.setPixel(x, y,
                hsv(hue, 0.85f, brightness)
            );
        }
    }

    matrix.update();
}

