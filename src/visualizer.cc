#include <Arduino.h>
#include <matrix/core.hh>
#include <matrix/visualizer.hh>

#include <fft/arduinoFFT.h>
#include <cmath>
#include <cstring>
#include <algorithm>

// Config
constexpr auto noise              = 300;
constexpr auto num_samples        = 512;
constexpr auto sampling_freq      = 40'000;
constexpr auto sampling_period_us = [] {
  return (int)(round(1'000'000) * 1.0f / (float)sampling_freq);
}();


namespace {

  // Variables
  double vReal[num_samples];
  double vImag[num_samples];
  auto fft = ArduinoFFT<double>{vReal, vImag, num_samples, sampling_freq};

  void fillData() {
    auto nextSample = micros();
    for(auto i{0uz}; i < num_samples; ++i) {
      vReal[i] = analogRead(Config::pinMic);
      vImag[i] = 0.0;
      nextSample += sampling_period_us;

      while(static_cast<int32_t>(micros() - nextSample) < 0);
    }
  }

  inline auto calcColor(auto& color1, auto& color2, float t) {
    t = t * t * t;

    auto lerp = [&](auto& r, auto& a, auto& b) {
      r = (1.0f - t)*a + t*b;
    };

    Matrix::Color new_color;
    lerp(new_color.r, color1.r, color2.r);
    lerp(new_color.g, color1.g, color2.g);
    lerp(new_color.b, color1.b, color2.b);

    return new_color;
  }

}

// Private API
void Visualizer::processData() {
  fft.dcRemoval();
  fft.windowing(FFT_WIN_TYP_HAMMING, FFT_FORWARD);
  fft.compute(FFT_FORWARD);
  fft.complexToMagnitude();

  for(auto i{2uz}; i < (num_samples/2); ++i)
    if(vReal[i] > noise) {
      if (i <= 1)          bands_buffer[0]  += (int)vReal[i];
      else if (i <= 2)     bands_buffer[1]  += (int)vReal[i];
      else if (i <= 3)     bands_buffer[2]  += (int)vReal[i];
      else if (i <= 4)     bands_buffer[3]  += (int)vReal[i];
      else if (i <= 5)     bands_buffer[4]  += (int)vReal[i];
      else if (i <= 7)     bands_buffer[5]  += (int)vReal[i];
      else if (i <= 9)     bands_buffer[6]  += (int)vReal[i];
      else if (i <= 13)    bands_buffer[7]  += (int)vReal[i];
      else if (i <= 18)    bands_buffer[8]  += (int)vReal[i];
      else if (i <= 25)    bands_buffer[9]  += (int)vReal[i];
      else if (i <= 35)    bands_buffer[10] += (int)vReal[i];
      else if (i <= 49)    bands_buffer[11] += (int)vReal[i];
      else if (i <= 68)    bands_buffer[12] += (int)vReal[i];
      else if (i <= 95)    bands_buffer[13] += (int)vReal[i];
      else if (i <= 132)   bands_buffer[14] += (int)vReal[i];
      else                 bands_buffer[15] += (int)vReal[i];
    }

  for(auto i{0uz}; i < Visualizer::num_bands; i++) {
    auto height = bands_buffer[i] / 500.0f * sensitivity;
    if(height > Visualizer::num_bands)
      height = Visualizer::num_bands;
    bands_buffer[i] = height;
  }
}

void Visualizer::drawVU() {
  for(auto i{0uz}; i < Visualizer::num_bands; i++) {
    auto band  = bands[i];
    auto pos_y = 14;

    Matrix::instance().setPixel(i, 15, color_a);

    for(auto a{1uz}; a < band; a++, pos_y--)
      Matrix::instance().setPixel(i, pos_y, 
        calcColor(color_a, color_b, (15.0f - (float)pos_y) / 15.0f)
      );
  }
}

void Visualizer::updateState() {
  for(auto i{0uz}; i < Visualizer::num_bands; i++) {
    if(bands_buffer[i] > bands[i])
      bands[i] = bands_buffer[i];
    else if(bands[i] > 0)
      bands[i]--;
  }

  // delay(10);
}


// Public API
void Visualizer::begin() {
  analogReadResolution(8);
}


void Visualizer::update() {
  Matrix::instance().clearCanvas();
  std::memset(bands_buffer, 0, sizeof(bands_buffer));

  fillData();
  processData();
  updateState();
  drawVU();

  Matrix::instance().update();
}
