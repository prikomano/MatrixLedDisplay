#include <Arduino.h>
#include <matrix/core.hh>
#include <cstddef>
#include <cassert>
#include <cstdint>

using std::size_t;

// Private
namespace {

  class RawData : Singleton {
    rmt_data_t raw_bits[Config::numBits];  

    static constexpr auto highData = 
      rmt_data_t{.duration0 = 2, .level0 = 1, .duration1 = 1, .level1 = 0};
    static constexpr auto lowData  = 
      rmt_data_t{.duration0 = 1, .level0 = 1, .duration1 = 2, .level1 = 0};

    public: 
      static RawData& instance() {
        static auto data = RawData{};
        return data;
      }

      void setByte(size_t i, std::byte byte) {
        // assert(i < Config::numBytes);
        // for(auto bit{0uz}; bit < 8; bit++)
        //   raw_bits[i * 8 + bit] = ((static_cast<int8_t>(byte) >> bit) & 0b1) ? highData : lowData;

        assert(i < Config::numBytes);
        for(auto bit{0uz}; bit < 8; bit++)
          raw_bits[i * 8 + bit] = ((static_cast<int8_t>(byte) >> (8-1 - bit)) & 0b1) ? highData : lowData;
      }

      void write() {
        rmtWrite(Config::pinOutput, raw_bits, Config::numBits, RMT_WAIT_FOR_EVER); 
      }

  };

}

// Functions
void Matrix::begin() {
  rmtInit(Config::pinOutput, RMT_TX_MODE, RMT_MEM_NUM_BLOCKS_1, Config::frequency);
}

void Matrix::setPixel(size_t i, Color c) {
  auto sendByte = [&](auto index, auto color) {
    RawData::instance().setByte(
      index, 
      std::byte{static_cast<uint8_t>((float)color * brightness)}
    );
  };

  // RawData::instance().setByte(i * Config::bytesPerLed + 0, std::byte{c.g});
  // RawData::instance().setByte(i * Config::bytesPerLed + 1, std::byte{c.r});
  // RawData::instance().setByte(i * Config::bytesPerLed + 2, std::byte{c.b});
  sendByte(i * Config::bytesPerLed + 0, c.g);
  sendByte(i * Config::bytesPerLed + 1, c.r);
  sendByte(i * Config::bytesPerLed + 2, c.b);
}

void Matrix::setPixel(int x, int y, Color c) {
  auto init_pos = size_t{ x + y * Config::width };
  this->setPixel(init_pos, c);
}

void Matrix::clearCanvas(Color c) {
  for(auto i{0uz}; i < Config::numLeds; i++)
    this->setPixel(i, c);
}

void Matrix::update() {
  RawData::instance().write();  
  delayMicroseconds(55);
}



