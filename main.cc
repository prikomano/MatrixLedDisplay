#include <Arduino.h>
#include <matrix/core.hh>
#include <matrix/text.hh>
#include <matrix/visualizer.hh>

auto& matrix = Matrix::instance(); 
auto& text_manager = TextManager::instance();

void setup() {

  Serial.begin(115200);
  matrix.begin();
  matrix.clearCanvas({.r = 255});
  Matrix::instance().update();

  delay(1'000);
  matrix.clearCanvas();

  Visualizer::instance().begin();
}

void loop() {
  
  Visualizer::instance().update();
  //text_manager.update();
  //delay(50);

}
