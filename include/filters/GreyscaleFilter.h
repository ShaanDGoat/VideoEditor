#ifndef GREYSCALEFILTER_H_
#define GREYSCALEFILTER_H_

#include "filters/SimpleFilter.h"

namespace csci3081 {

class GreyscaleFilter : public SimpleFilter {
protected:
<<<<<<< HEAD
  virtual Color applyAtPixel(const Color& color) override {
=======
  virtual Color applyAtPixel(const Color& color) const override {
>>>>>>> 50334c95851049b52d1fd51d52ab5977f726feb5
    int luminance = color.getLuminance();
    return Color(luminance, luminance, luminance, color.alpha());
  }
};

} // namespace csci3081

#endif // GREYSCALEFILTER_H_
