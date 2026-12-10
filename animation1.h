
#include <cmath>
#include <cstdint>

void animateAurora() {
    constexpr int W = 16;
    constexpr int H = 16;
    constexpr uint32_t frameTime = 1000000UL / 70;

    static uint32_t lastFrame = 0;
    static uint32_t startTime = 0;
    static bool initialized = false;

    const auto hsv = [](float h, float s, float v) -> Matrix::Color {
        h = fmodf(h, 360.0f);
        if(h < 0) h += 360.0f;

        const float c = v * s;
        const float x = c * (1.0f - fabsf(
            fmodf(h / 60.0f, 2.0f) - 1.0f
        ));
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

    if(static_cast<uint32_t>(now - lastFrame) < frameTime)
        return;

    lastFrame = now;

    // Real elapsed time in seconds
    const float t = (now - startTime) / 1000000.0f;

    for(int y = 0; y < H; ++y) {
        for(int x = 0; x < W; ++x) {
            const float fx = x / 15.0f;
            const float fy = y / 15.0f;

            const float wave1 =
                sinf(fx * 6.0f + t * 1.4f);

            const float wave2 =
                cosf(fy * 5.0f - t * 1.1f);

            const float wave3 =
                sinf((fx + fy) * 5.0f - t * 0.8f);

            const float energy =
                (wave1 + wave2 + wave3 + 3.0f) / 6.0f;

            const float hue =
                190.0f + energy * 100.0f
                + sinf(t * 0.5f + fx * 3.0f) * 25.0f;

            const float brightness =
                0.12f + energy * 0.88f;

            matrix.setPixel(x, y, hsv(hue, 0.9f, brightness));
        }
    }

    matrix.update();
}

