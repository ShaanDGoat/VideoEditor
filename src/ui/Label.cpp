#include "ui/Label.h"

namespace csci3081 {

Label::Label(float x, float y, float w, float h, const std::string &text,
             ColorRole colorRole, int fontSize)
    : Glyph(x, y, w, h), colorRole(colorRole), text(text), fontSize(fontSize),
      textRenderer(nullptr), textImage(nullptr), labelTexture(nullptr) {

  textRenderer = new Text(text, Color(255, 255, 255, 255), fontSize);
  textImage = textRenderer->renderToImage();

  labelTexture = new Texture(*textImage);
  addTexture(*labelTexture);
}

Label::~Label() {
  delete textRenderer;
  delete textImage;
  delete labelTexture;
}

void Label::onThemeChanged(const Theme &newTheme) {
  updateImage(newTheme.getColor(colorRole));
}

void Label::setText(const std::string &text) {
  this->text = text;
  if (textRenderer) {
    textRenderer->setText(text);
    if (textImage) {
      delete textImage;
    }
    textImage = textRenderer->renderToImage();

    // Recreate texture
    delete labelTexture;
    labelTexture = new Texture(*textImage);
    std::vector<Texture *> txs;
    txs.push_back(labelTexture);
    setTextures(txs);
  }
}

void Label::updateImage(const Color &color) {
  if (textRenderer) {
    textRenderer->setColor(color);
    if (textImage) {
      delete textImage;
    }
    textImage = textRenderer->renderToImage();

    // Recreate texture
    delete labelTexture;
    labelTexture = new Texture(*textImage);
    std::vector<Texture *> txs;
    txs.push_back(labelTexture);
    setTextures(txs);
  }
}

} // namespace csci3081
