#ifndef SIMPLEFILTER_H_
#define SIMPLEFILTER_H_

#include "filters/IFilter.h"

namespace csci3081 {

/**
 * @brief Base class using Template Method Pattern for pixel-by-pixel filters
 */
class SimpleFilter : public IFilter {
public:
<<<<<<< HEAD
  virtual void Apply(const Image& original, Image& filtered) final {
=======
  virtual void Apply(const Image& original, Image& filtered) const final {
>>>>>>> 50334c95851049b52d1fd51d52ab5977f726feb5
    filtered = original;
    for (int x = 0; x < original.getWidth(); ++x) {
      for (int y = 0; y < original.getHeight(); ++y) {
        Color color = original.getPixel(x, y);
        Color newColor = applyAtPixel(color);
        filtered.setPixel(x, y, newColor);
      }
    }
  }

protected:
<<<<<<< HEAD
  virtual Color applyAtPixel(const Color& color) = 0;
=======
  virtual Color applyAtPixel(const Color& color) const = 0;
>>>>>>> 50334c95851049b52d1fd51d52ab5977f726feb5
};

} // namespace csci3081

#endif // SIMPLEFILTER_H_
