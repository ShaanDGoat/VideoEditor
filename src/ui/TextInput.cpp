#include "ui/TextInput.h"
#include <iostream>

namespace csci3081 {

TextInput::TextInput(float x, float y, float w, float h, const std::string &initialText,
                       const Color &color)
    : Button(x, y, w, h, Image(10, 10), []() {}, nullptr), currentText(initialText), textColor(color) {
  
  this->onClickCallback = [this]() {
      this->setFocused(true);
  };
  
  textRenderer = nullptr;
  textImage = nullptr;
  updateTextTexture();
}

TextInput::~TextInput() {
  if (textRenderer) delete textRenderer;
  if (textImage) delete textImage;
}

void TextInput::setText(const std::string &text) {
  currentText = text;
  updateTextTexture();
}

void TextInput::setFocused(bool focused) {
  this->focused = focused;
}

void TextInput::onChar(char c) {
  // Only allow RGB vals
  if (currentText.length() < 3 && isdigit(c)) {
      currentText += c;
      updateTextTexture();
  }
}

void TextInput::onBackspace() {
  if (!currentText.empty()) {
      currentText.pop_back();
      updateTextTexture();
  }
}

// Update the preview box to display the RGB value of the inputs on the 10x10 box
void TextInput::updateTextTexture() {
  if (textRenderer) delete textRenderer;
  if (textImage) delete textImage;
  
  std::string renderText;
  if (currentText.empty()) {
    renderText = " ";
  } else {
    renderText = currentText;
  }
  
  textRenderer = new Text(renderText, textColor, 32, "Roboto-Regular.ttf");
  textImage = textRenderer->renderToImage();
  
  int imgW = textImage->getWidth();
  int imgH = textImage->getHeight();
  
  Image composite(imgW, imgH);
  
  Color white(255, 255, 255, 255);
  for(int x=0; x<imgW; x++) {
      for(int y=0; y<imgH; y++) {
          composite.setPixel(x, y, white);
      }
  }
  
  for(int x=0; x<imgW; x++) {
      for(int y=0; y<imgH; y++) {
          Color c = textImage->getPixel(x, y);
          if (c.alpha() > 0) {
              composite.setPixel(x, y, c);
          }
      }
  }
  
  Button::update(composite);
}

void TextInput::draw() const {
  Button::draw();
}

} // namespace csci3081
