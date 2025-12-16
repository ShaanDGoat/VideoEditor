#ifndef UI_LABEL_H_
#define UI_LABEL_H_

#include "graphics/Color.h"
#include "graphics/Glyph.h"
#include "graphics/Text.h"
#include "graphics/Texture.h"
#include "ui/ThemeManager.h"
#include <string>

namespace csci3081 {

/**
 * @brief UI label for updating text display
 */
class Label : public Glyph, public IThemeObserver {
public:
  Label(float x, float y, float w, float h, const std::string &text,
        ColorRole colorRole = ColorRole::TEXT_PRIMARY, int fontSize = 40);

  ~Label();

  /**
   * @brief Handle theme changes
   * @param newTheme The new theme
   */
  void onThemeChanged(const Theme &newTheme) override;

  /**
   * @brief Set text directly
   * @param text The new text
   */
  void setText(const std::string &text);

private:
  Text *textRenderer;
  Image *textImage;
  Texture *labelTexture;
  ColorRole colorRole;
  std::string text;
  int fontSize;

  /**
   * @brief Update the label image
   * @param color The color to use for the text
   */
  void updateImage(const Color &color);
};

} // namespace csci3081

#endif
