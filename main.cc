#include <Arduino.h>
#include <matrix/core.hh>
#include <matrix/text.hh>

auto& matrix = Matrix::instance(); 

void setup() {
  matrix.begin();
  matrix.clearCanvas();

  Serial.begin(115200);
  TextManager::setText("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz");

  delay(1000);
  matrix.clearCanvas({.r = 255, .g = 255, .b = 255});
  matrix.update();
  delay(10'000);
}

void loop() {
  
  TextManager::update();
  delay(80);

  //for(int i = 0; i < 20; i++) {
  //  matrix.clearCanvas();
  //  TextManager::renderChar(i, 'A');
  //  matrix.update(); 
  //  delay(100);
  //}

  //for(int i = 20; i >= -10; i--) {
  //  matrix.clearCanvas();
  //  TextManager::renderChar(i, 'a');
  //  matrix.update(); 
  //  delay(100);

  //}


  // matrix.update(); 

  // matrix.clearCanvas();
}
