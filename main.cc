#include <Arduino.h>
#include <matrix/core.hh>

void setup() {
  getMatrix().clearCanvas();

}

void pintarDeUnColor(Matrix::Color c) {
  for(auto i = 0; i < 16*16; i++) {
    getMatrix().setPixel(i, c);
    getMatrix().update();
    delayMicroseconds(55);
  }
}

void loop() {

  pintarDeUnColor({.r = 255});
  pintarDeUnColor({.g = 255});
  pintarDeUnColor({.b = 255});

  getMatrix().clearCanvas();
}
