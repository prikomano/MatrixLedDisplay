
#include <cmath>
#include <cstdint>

void animateConnectionBeat() {
    constexpr int W = 16;
    constexpr int H = 16;

    constexpr uint32_t frameInterval = 1000000UL / 70;

    constexpr float maxRadius = 11.2f;
    constexpr float waveWidth = 0.9f;
    constexpr float waveStrength = 0.22f;

    constexpr float pulseWidth = 0.18f;
    constexpr float maxWhiteness = 0.72f;

    // Centered 6x6 connection logo.
    static constexpr uint8_t logo[6][6] = {
        {0, 1, 0, 0, 1, 0},
        {1, 0, 0, 0, 0, 1},
        {1, 0, 1, 1, 0, 1},
        {1, 0, 1, 1, 0, 1},
        {1, 0, 0, 0, 0, 1},
        {0, 1, 0, 0, 1, 0}
    };

    static uint32_t lastFrame = 0;
    static uint32_t lastUpdate = 0;
    static float phase = 0.0f;
    static bool initialized = false;

    const uint32_t now = micros();

    if(!initialized) {
        initialized = true;
        lastFrame = now;
        lastUpdate = now;
    } else {
        if(now - lastFrame < frameInterval)
            return;

        const uint32_t elapsed = now - lastUpdate;

        lastFrame = now;
        lastUpdate = now;

        // One complete beat per second.
        phase += elapsed * 0.000001f;
        phase -= static_cast<uint32_t>(phase);
    }

    // Distance from the nearest beat.
    const float beatDistance =
        (phase < 0.5f) ? phase : 1.0f - phase;

    // Quadratic pulse envelope.
    float pulseProgress = beatDistance / pulseWidth;

    if(pulseProgress > 1.0f)
        pulseProgress = 1.0f;

    const float pulseBase =
        1.0f - pulseProgress * pulseProgress;

    const float pulse = pulseBase * pulseBase;

    // Original logo color.
    constexpr Matrix::Color blue = {
        .r = 18,
        .g = 85,
        .b = 255
    };

    // Blend blue towards white.
    const float whiteMix = pulse * maxWhiteness;

    const Matrix::Color logoColor = {
        .r = static_cast<uint8_t>(
            blue.r + (255 - blue.r) * whiteMix
        ),
        .g = static_cast<uint8_t>(
            blue.g + (255 - blue.g) * whiteMix
        ),
        .b = 255
    };

    // Circular wave expansion.
    const float cx = (W - 1) * 0.5f;
    const float cy = (H - 1) * 0.5f;

    const float radius = phase * maxRadius;
    const float radiusSquared = radius * radius;

    // Fade the wave as it reaches the edges.
    float edgeFade = 1.0f;

    if(phase > 0.78f) {
        float u = (phase - 0.78f) / 0.21f;
        if(u > 1.0f) u = 1.0f;

        const float smooth = u * u * (3.0f - 2.0f * u);
        edgeFade = 1.0f - smooth;
    }

    for(int y = 0; y < H; ++y) {
        for(int x = 0; x < W; ++x) {

            // Draw the logo on top of the background.
            if(x >= 5 && x <= 10 && y >= 5 && y <= 10
                && logo[y - 5][x - 5]) {

                matrix.setPixel(x, y, logoColor);
                continue;
            }

            // Squared Euclidean distance from the center.
            const float dx = x - cx;
            const float dy = y - cy;

            const float distanceSquared =
                dx * dx + dy * dy;

            // Approximate radial distance from the wavefront.
            const float radialDelta =
                fabsf(distanceSquared - radiusSquared)
                / (2.0f * (radius + 0.5f));

            // Quadratic wave intensity.
            const float q = radialDelta / waveWidth;

            float ring = 0.0f;

            if(q < 1.0f) {
                const float remaining = 1.0f - q;
                ring = remaining * remaining;
            }

            const float glow =
                ring * edgeFade * waveStrength;

            // Very dark blue background with a subtle blue wave.
            const Matrix::Color background = {
                .r = static_cast<uint8_t>(0.5f + glow * 12.0f),
                .g = static_cast<uint8_t>(1.0f + glow * 42.0f),
                .b = static_cast<uint8_t>(3.0f + glow * 210.0f)
            };

            matrix.setPixel(x, y, background);
        }
    }

    matrix.update();
}

