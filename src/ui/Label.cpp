#include "ui/Label.h"

namespace csci3081 {

Label::Label(float x, float y, float w, float h, const std::string &text,
             ColorRole colorRole, int fontSize)
    : Glyph(x, y, w, h), colorRole(colorRole), text(text), fontSize(fontSize),
      textRenderer(nullptr), textImage(nullptr) {

  textRenderer = new Text(text, Color(255, 255, 255, 255), fontSize);
  textImage = textRenderer->renderToImage();
  update(*textImage);
}

Label::~Label() {
  delete textRenderer;
  delete textImage;
}

void Label::onThemeChanged(const Theme &newTheme) {
  updateImage(newTheme.getColor(colorRole));
}

void Label::setText(const std::string &newText) {
  text = newText;
  if (textRenderer) {
    textRenderer->setText(newText);
    if (textImage) {
      delete textImage;
    }
    textImage = textRenderer->renderToImage();
    update(*textImage);
  }
}

void Label::updateImage(const Color &color) {
  if (textRenderer) {
    textRenderer->setColor(color);
    if (textImage) {
      delete textImage;
    }
    textImage = textRenderer->renderToImage();
    update(*textImage);
  }
}

} // namespace csci3081
