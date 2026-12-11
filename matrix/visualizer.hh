#pragma once

#include <matrix/core.hh>

class Visualizer : Singleton {
  Visualizer() = default;

  static constexpr auto num_bands = 16;

  int bands_buffer[num_bands];
  uint8_t bands[num_bands]{};
  float sensitivity{1.0f}; 
  Matrix::Color color_a{.r = 255};
  Matrix::Color color_b{.b = 255};
  
  void drawVU();
  void processData();
  void updateState();
  

  public:
    static auto& instance() {
      static auto v = Visualizer{};
      return v;
    }

    void begin();
    void update();

    void setSensitivity(float s) {
      this->sensitivity = s;
    }

    void setColors(Matrix::Color a, Matrix::Color b) {
      this->color_a = a;
      this->color_b = b;
    }

    // Getters
    auto getSensitivity() const {
      return this->sensitivity;
    }

    auto getColorA() const {
      return this->color_a;    
    }

    auto getColorB() const {
      return this->color_b;    
    }
    

};


