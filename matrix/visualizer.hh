#pragma once

#include <matrix/core.hh>

class Visualizer : Singleton {
  Visualizer() = default;

  static constexpr auto num_bands = 16;

  int bands_buffer[num_bands];
  uint8_t bands[num_bands]{};
  float sensitivity{1.0f}; 
  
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

    }
};


