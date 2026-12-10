#include <Arduino.h>
#include <matrix/core.hh>
#include <matrix/text.hh>
#include <matrix/visualizer.hh>


enum class State {
  VISUALIZER = 0,
  TEXT,
  ANIM1,
  ANIM2,
  WEB
};

auto& matrix        = Matrix::instance(); 
auto& text_manager  = TextManager::instance();
auto& visualizer    = Visualizer::instance();
auto  current_state = State::VISUALIZER;

#include "animation1.h"
#include "animation2.h"
#include "animation3.h"

void setup() {
  pinMode(Config::pinButton, INPUT_PULLUP);

  Serial.begin(115200);
  matrix.begin();
  matrix.clearCanvas();
  matrix.update();

  visualizer.begin();
  text_manager.setText("Example");
}

void loop() {
  
  switch(current_state) {
    case State::ANIM1:
      animateAurora();
      break;

    case State::ANIM2:
      animateCurrents();
      break;

    case State::WEB:
      animateConnectionBeat();
      break;

    case State::TEXT:
      text_manager.update();
      delay(50);
      break;

    case State::VISUALIZER:
      visualizer.update();
      break;
  }

  //text_manager.update();
  //delay(50);

  // button events
  if(!digitalRead(Config::pinButton)) {
    if(current_state == State::WEB) {
      current_state = static_cast<State>(0);

    }
    else {
      int n = static_cast<int>(current_state)+1;
      current_state = static_cast<State>(n);
    }

    delay(10);
    while(!digitalRead(Config::pinButton));
    delay(200);

    matrix.clearCanvas();
    matrix.update();
  }
}
