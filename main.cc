#include <Arduino.h>
#include <matrix/core.hh>
#include <matrix/text.hh>
#include <matrix/visualizer.hh>

#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>

// Local objects
namespace {

  String esc(const String& s) {
    String o;
    for (char c : s) {
      if (c == '"' || c == '\\') o += '\\';
      if ((uint8_t)c >= 32) o += c;     
    }
    return o;
  }

  String color2text(const Matrix::Color& c) {
    char b[8];
    snprintf(b, sizeof(b), "%02x%02x%02x", c.r, c.g, c.b);
    return b;
  }

  String color2textHex(const Matrix::Color& c) {
    char b[8];
    snprintf(b, sizeof(b), "#%02x%02x%02x", c.r, c.g, c.b);
    return b;
  }

  enum class State {
    VISUALIZER = 0,
    TEXT,
    ANIM1,
    DRAW,
    WEB
  };
  
  auto& matrix        = Matrix::instance(); 
  auto& text_manager  = TextManager::instance();
  auto& visualizer    = Visualizer::instance();
  auto  current_state = State::VISUALIZER;

  auto server = WebServer{80};
  auto prefs  = Preferences{};

  Matrix::Color draw[16*16]{};

}

#include "website.h"

#include "animation1.h"
#include "animation2.h"

void setup() {
  auto getColor = [](const auto& text, int padding = 1) {
    char buff[7];
    memcpy(buff, text.c_str()+padding, 6);

    buff[6] = '\0';

    uint32_t c = strtoul(buff, nullptr, 16);
    uint8_t c_r = c >> 16;
    uint8_t c_g = (c >> 8) & 0xff;
    uint8_t c_b = c & 0xff;

    return Matrix::Color{.r = c_r, .g = c_g, .b = c_b};
  };

  auto getDrawString = [&] {
    String str;
    for(auto i = 0; i < 16*16; i++)
      str += color2text(draw[i]);

    return str;
  };

  pinMode(Config::pinButton, INPUT_PULLUP);

  Serial.begin(115200);
  matrix.begin();
  matrix.clearCanvas();
  matrix.update();

  visualizer.begin();
  text_manager.setText("Example");
  prefs.begin("matrix", false);


  // Callbacks
  server.on("/", HTTP_GET, [] { server.send_P(200, "text/html", site_html); }); 

  server.on("/text", HTTP_POST, [&] {
    text_manager.setColor(getColor(server.arg("color")));
    text_manager.setText(server.arg("text").c_str());
    text_manager.setSpeed(server.arg("speed").toInt());
    
    server.send(204);
  });

  server.on("/visualizer", HTTP_POST, [&] {
    visualizer.setColors(
      getColor(server.arg("color1")), getColor(server.arg("color2"))
    );

    visualizer.setSensitivity(server.arg("sensitivity").toFloat());
    server.send(204);
  });

  server.on("/brightness", HTTP_POST, [&] {
    matrix.setBrightness(server.arg("brightness").toInt());
    server.send(204);
  });

  server.on("/draw", HTTP_POST, [&] {
    String pixels = server.arg("pixels");   

    if(pixels.length() == 16*16*6)
      for(auto i = 0; i < 16*16; i++)
        draw[i] = getColor(pixels, i * 6);

    server.send(204);
  });

  server.on("/state", HTTP_GET, [&] {

    String j = "{\"text\":\"" + esc(text_manager.getText().c_str()) + 
               "\",\"color\":\""     + color2textHex(text_manager.getColor()) +
               "\",\"speed\":"       + text_manager.getSpeed() + 
               ",\"color1\":\""      + color2textHex(visualizer.getColorA()) +
               "\",\"color2\":\""    + color2textHex(visualizer.getColorB()) +
               "\",\"sensitivity\":" + String(visualizer.getSensitivity(), 1) +
               ",\"brightness\":"    + int(matrix.getBrightness() * 100) +
               ",\"pixels\":\""      + getDrawString() + "\"}";

    server.send(200, "application/json", j);
  });

  // Load data
  auto brightness = 1.0f;
  auto sensitivity = 1.0f;
  auto speed   = 1;
  auto color_a = Matrix::Color{.r = 255};
  auto color_b = Matrix::Color{.b = 255};
  auto color   = Matrix::Color{.r = 255};
  String text  = "Example"; 

  if(prefs.getBool("init")) {
    brightness = prefs.getFloat("brightness");
    sensitivity = prefs.getFloat("sensitivity");
    
    prefs.getBytes("colorA", &color_a, sizeof(Matrix::Color));
    prefs.getBytes("colorB", &color_b, sizeof(Matrix::Color));
    text = prefs.getString("text"); 

    prefs.getBytes("textColor", &color, sizeof(Matrix::Color));
    speed = prefs.getInt("speed");

    prefs.getBytes("pixels", &draw, sizeof(draw)); 
  }

  matrix.setBrightnessF(brightness);
  visualizer.setSensitivity(sensitivity);
  visualizer.setColors(color_a, color_b);
  text_manager.setSpeed(speed);
  text_manager.setText(text.c_str());
  text_manager.setColor(color);
}

void loop() {

  
  switch(current_state) {
    case State::ANIM1:
      animateAurora();
      break;

    case State::WEB:
      server.handleClient();

      animateConnectionBeat();
      break;

    case State::TEXT:
      text_manager.update();
      delay(50 - (1 - text_manager.getSpeed()) * 4);
      break;

    case State::VISUALIZER:
      visualizer.update();
      break;

    default:
      break;
  }


  // button events
  if(!digitalRead(Config::pinButton)) {
    delay(20);
    while(!digitalRead(Config::pinButton));
    delay(200);

    if(current_state == State::WEB) {
      current_state = static_cast<State>(0);

      server.stop();
      WiFi.softAPdisconnect(true);
      WiFi.mode(WIFI_OFF);

      // Save data
      prefs.putFloat("brightness", matrix.getBrightness());
      prefs.putFloat("sensitivity", visualizer.getSensitivity());

      auto color_a = visualizer.getColorA();
      auto color_b = visualizer.getColorB();
      prefs.putBytes("colorA", &color_a, sizeof(Matrix::Color));
      prefs.putBytes("colorB", &color_b, sizeof(Matrix::Color));

      prefs.putString("text", text_manager.getText());
      auto color = text_manager.getColor();
      prefs.putBytes("textColor", &color, sizeof(Matrix::Color));
      prefs.putInt("speed", text_manager.getSpeed());

      prefs.putBool("init", true);
      prefs.putBytes("pixels", &draw, sizeof(draw));
    }
    else {
      int n = static_cast<int>(current_state)+1;
      current_state = static_cast<State>(n);

      if (current_state == State::WEB) {
        WiFi.mode(WIFI_AP);
        WiFi.softAP(Config::wifiName, Config::wifiPassword);
        // WiFi.setTxPower(WIFI_POWER_8_5dBm);
        WiFi.setTxPower(WIFI_POWER_11dBm);
        server.begin();
      }
    }



    matrix.clearCanvas();
    if (current_state == State::DRAW) 
      for(auto i = 0; i < 16*16; i++)
        matrix.setPixel(i, draw[i]);
    matrix.update();
  }

}
