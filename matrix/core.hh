#pragma once

#include <cstdint>
#include <cstddef>

class Singleton {
  protected:
    Singleton()  = default;

  public:
    Singleton(const Singleton&) = delete;
    Singleton& operator=(const Singleton&) = delete;
};

namespace Config {
  constexpr auto width       = 16;
  constexpr auto height      = 16;
  constexpr auto pinOutput   = 4;
  constexpr auto pinMic      = 3;
  constexpr auto pinButton   = 2;

  constexpr auto numLeds     = 256;  
  constexpr auto bytesPerLed = 3; // GRB
  constexpr auto bitsPerLed  = bytesPerLed * 8;
  constexpr auto frequency   = 2'500'000;

  constexpr auto numBits  = numLeds * bitsPerLed;
  constexpr auto numBytes = numLeds * bytesPerLed;

  constexpr auto letterSpacing = 2; 

  constexpr const char* wifiName     = "FACUMATRIZ";
  constexpr const char* wifiPassword = "matrizdefacu5901";
}

// Matrix
class Matrix : private Singleton {
  Matrix() = default;
  float brightness{1.0f};

  public:
    union Color {
      struct {
        uint8_t r, g, b;
      };

      uint8_t bytes[3];
    };

    static auto& instance() {
      static auto matrix = Matrix{};
      return matrix;
    }

    void begin();
    void setPixel(size_t i, Color c); // Raw mode
    void setPixel(int x, int y, Color c);
    void clearCanvas(Color = {0, 0, 0});
    void update();

    void setBrightnessF(float b) {
      this->brightness = b;
    }

    void setBrightness(int b) {
      setBrightnessF(static_cast<float>(b) / 100.0f);
    }

    float getBrightness() const {
      return this->brightness;    
    }
};

// Helper
// inline auto& getMatrix() {
//   return Matrix::instance();
// }
