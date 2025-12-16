#ifndef UI_TEXT_INPUT_H
#define UI_TEXT_INPUT_H

#include "graphics/Color.h"
#include "graphics/Text.h"
#include "ui/Button.h"
#include <string>

namespace csci3081 {

/**
 * @brief Button that allows text input (RGB vals only)
 */
class TextInput : public Button {
public:
  TextInput(float x, float y, float w, float h, const std::string &initialText = "",
             const Color &color = Color(0, 0, 0, 255));

  virtual ~TextInput();

  void setText(const std::string &text);
  std::string getText() const { return currentText; }
  
  void setFocused(bool focused);
  bool isFocused() const { return focused; }

  void onChar(char c);
  void onBackspace();

  virtual void draw() const override;

private:
  std::string currentText;
  Color textColor;
  Text *textRenderer;
  Image *textImage;
  bool focused = false;
  
  void updateTextTexture();
};

} // namespace csci3081

#endif
