#include <Arduino.h>
#include <matrix/core.hh>
#include <matrix/text.hh>
#include <matrix/chars.hh>

#include <cstdint>
#include <cstddef>
#include <string_view>

namespace {

  auto getCharData(char c) {
    if (c >= 'A' && c <= 'Z')
      return FONT_UPPER[c - 'A'];
  
    if (c >= 'a' && c <= 'z')
      return FONT_LOWER[c - 'a'];
  
    return Char{};
  }

}



// Private functions
void TextManager::renderChar(int position, char c) {
  auto charData = getCharData(c);

  // Check if its in the screen
  if (position <= -static_cast<int>(charData.size) || position > Config::width)
    return;

  auto drawX   = (position < 0) ? 0 : position;
  auto offsetX = 0;
  auto width   = 0;

  if(position < 0) {
    width   = charData.size - (-position);
    offsetX = -position;
  }
  else if(position > (Config::width - charData.size))
   width = Config::width - position;
  else
    width = charData.size;

  // Draw
  auto& matrix = Matrix::instance();
  for(auto x{0uz}; x < width; x++)
    for(auto y{0uz}; y < 14; y++) {

      auto shouldDraw = (charData.bits[y] & (0b1000'0000 >> x >> offsetX)) > 0;
      if(shouldDraw)
        matrix.setPixel(drawX + x, y+1, this->color);
    }

}



// Public functions
void TextManager::setText(std::string_view newText) {
  position = 0;
  textReference = std::string{newText};

  max_position = 0;
  for(char c : newText)
    max_position += getCharData(c).size + Config::letterSpacing;
}

// Setters
void TextManager::setColor(Matrix::Color c) {
  color = c;
}

void TextManager::setSpeed(int s) {
  speed = s;
}

void TextManager::update() {
  auto& matrix = Matrix::instance();
  matrix.clearCanvas();

  auto current_cursor = position;
  for(char c : textReference) {
    renderChar(current_cursor, c);
    current_cursor += getCharData(c).size + Config::letterSpacing;
  }

  if(-position > max_position)
    position = 16;
  else
    position -= this->speed;

  matrix.update();
}

