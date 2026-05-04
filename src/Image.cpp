#include "Image.h"
#include <cmath>

// Image::Image() : PNG() {}

/**
* Creates an Image of the specified dimensions.
* @param width Width of the new image.
* @param height Height of the new image.
*/
// Image::Image(unsigned int width, unsigned int height) : PNG(width, height) {}

/**
* Lighten an Image by increasing the luminance of every pixel by 0.1.
* This function ensures that the luminance remains in the range [0, 1].
**/
void Image::lighten() {
    unsigned int width = this->width();
    unsigned int height = this->height();
    for (unsigned int x = 0; x < width; ++x) {
        for (unsigned int y = 0; y < height; ++y) {
            double& lum = getPixel(x,y).l;
            lum += 0.1;
            if (lum > 1.0) lum = 1.0;
        }
    }
}

/**
* Lighten an Image by increasing the luminance of every pixel by `amount`.
* This function ensures that the luminance remains in the range [0, 1].
*
* @param amount The desired increase in luminance.
**/
void Image::lighten(double amount) {
    unsigned int width = this->width();
    unsigned int height = this->height();
    for (unsigned int x = 0; x < width; ++x) {
        for (unsigned int y = 0; y < height; ++y) {
            double& lum = getPixel(x,y).l;
            lum += amount;
            if (lum > 1.0) lum = 1.0;
        }
    }
}

/**
* Darken an Image by decreasing the luminance of every pixel by 0.1.
* This function ensures that the luminance remains in the range [0, 1].
**/
void Image::darken() {
    unsigned int width = this->width();
    unsigned int height = this->height();
    for (unsigned int x = 0; x < width; ++x) {
        for (unsigned int y = 0; y < height; ++y) {
            double& lum = getPixel(x,y).l;
            lum -= 0.1;
            if (lum < 0.0) lum = 0.0;
        }
    }
}

/**
* Darkens an Image by decreasing the luminance of every pixel by `amount`.
* This function ensures that the luminance remains in the range [0, 1].
*
* @param amount The desired decrease in luminance.
**/
void Image::darken(double amount) {
    unsigned int width = this->width();
    unsigned int height = this->height();
    for (unsigned int x = 0; x < width; ++x) {
        for (unsigned int y = 0; y < height; ++y) {
            double& lum = getPixel(x,y).l;
            lum -= amount;
            if (lum < 0.0) lum = 0.0;
        }
    }
}


/**
* Saturates an Image by increasing the saturation of every pixel by 0.1.
* This function ensures that the saturation remains in the range [0, 1].
**/
void Image::saturate() {
    unsigned int width = this->width();
    unsigned int height = this->height();
    for (unsigned int x = 0; x < width; ++x) {
        for (unsigned int y = 0; y < height; ++y) {
            double& sat = getPixel(x,y).s;
            sat += 0.1;
            if (sat > 1.0) sat = 1.0;
        }
    }
}

/**
* Saturates an Image by increasing the saturation of every pixel by `amount`.
* This function ensures that the saturation remains in the range [0, 1].
*
* @param amount The desired increase in saturation.
**/
void Image::saturate(double amount) {
    unsigned int width = this->width();
    unsigned int height = this->height();
    for (unsigned int x = 0; x < width; ++x) {
        for (unsigned int y = 0; y < height; ++y) {
            double& sat = getPixel(x,y).s;
            sat += amount;
            if (sat > 1.0) sat = 1.0;
        }
    }
}

/**
* Desaturates an Image by decreasing the saturation of every pixel by 0.1.
* This function ensures that the saturation remains in the range [0, 1].
**/
void Image::desaturate() {
    unsigned int width = this->width();
    unsigned int height = this->height();
    for (unsigned int x = 0; x < width; ++x) {
        for (unsigned int y = 0; y < height; ++y) {
            double& sat = getPixel(x,y).s;
            sat -= 0.1;
            if (sat > 1.0) sat = 1.0;
        }
    }
}

/**
* Desaturates an Image by decreasing the saturation of every pixel by `amount`.
* This function ensures that the saturation remains in the range [0, 1].
*
* @param amount The desired decrease in saturation.
**/
void Image::desaturate(double amount) {
    unsigned int width = this->width();
    unsigned int height = this->height();
    for (unsigned int x = 0; x < width; ++x) {
        for (unsigned int y = 0; y < height; ++y) {
            double& sat = getPixel(x,y).s;
            sat -= amount;
            if (sat > 1.0) sat = 1.0;
        }
    }
}

/**
* Turns the image grayscale.
**/
void Image::grayscale() {
    unsigned int width = this->width();
    unsigned int height = this->height();
    for (unsigned int x = 0; x < width; ++x) {
        for (unsigned int y = 0; y < height; ++y) {
            double& sat = getPixel(x,y).s;
            sat = 0.0;
        }
    }
}


/**
* Rotates the color wheel by `degrees`. Rotating in a positive direction increases the degree of the hue.
* This function ensures that the hue remains in the range [0, 360] using modulo
*
* @param degrees The desired amount of rotation.
**/
void Image::rotateColor(double degrees) {
    unsigned int width = this->width();
    unsigned int height = this->height();
    for (unsigned int x = 0; x < width; ++x) {
        for (unsigned int y = 0; y < height; ++y) {
            // Could perhaps be optimized
            double& h = getPixel(x,y).h;
            h = h + degrees;
            while (h < 0.0) {
                h += 360;
            }
            h = std::fmod(h, 360.0);
        }
    }
}

/**
* Illinify the image.
**/
void Image::illinify() {
    unsigned int width = this->width();
    unsigned int height = this->height();
    for (unsigned int x = 0; x < width; ++x) {
        for (unsigned int y = 0; y < height; ++y) {
            // Could perhaps be optimized
            double& h = getPixel(x,y).h; // pixel hue
            // test if hue is closer to orange or blue (11 or 216)
            if (h <= 113.5 || h > 293.5) { // bounds may be wrong
                h = 11;
            } else {
                h = 216;
            }
        }
    }
}


/**
* Scale the Image by a given `factor`.
*
* For example:
* - A `factor` of 1.0 does not change the image.
* - A `factor` of 0.5 results in an image with half the width and half the height.
* - A `factor` of 2 results in an image with twice the width and twice the height.
*
* This function both resizes the Image and scales the contents.
*
* @param factor Scale factor.
**/
void Image::scale(double factor) {
    unsigned int width = this->width();
    unsigned int height = this->height();
    unsigned int scaled_width = (unsigned int)((double)width * factor);
    unsigned int scaled_height = (unsigned int)((double)height * factor);

    Image image_copy(*this);

    resize(scaled_width,scaled_height);

    for (unsigned int x = 0; x < scaled_width; ++x) {
        for (unsigned int y = 0; y < scaled_height; ++y) {
            unsigned int dx = x / factor;
            unsigned int dy = y / factor;

            if (dx >= width) dx = width - 1;
            if (dy >= height) dy = height - 1;

            cs225::HSLAPixel& p = getPixel(x,y);
            p = image_copy.getPixel(dx,dy);
        }
    }
}

/**
* Scales the image to fit within the size (`w` x `h`).  This function preserves
* the aspect ratio of the image, so the result will always be an image of width
* `w` or of height `h` (not necessarily both).
*
* For example, if the Image is currently (10, 20) and we want to scale to
* (100, 100), then this should scale the Image to (50, 100). Note that scaling
* the image to (100, 200) does not fit within the (100,100) dimensions given
* and is therefore incorrect.
*
* This function both resizes the Image and scales the contents.
*
* @param w Desired width of the scaled Image
* @param h Desired height of the scaled Image
**/
void Image::scale(unsigned w, unsigned h) {
    Image image_copy(*this);

    unsigned int width = this->width();
    unsigned int height = this->height();
    double aspect_ratio = ((double) width) / ((double) height);
    double ar_test = ((double) w) / ((double) h);
    if (ar_test > aspect_ratio) { // inputted width is too wide
        w = (unsigned)((double)h * aspect_ratio);
    } else { // inputted height is too high
        h = (unsigned)((double)w / aspect_ratio);
    }
    double factor = (double)w / (double)width;

    resize(w,h);

    for (unsigned int x = 0; x < w; ++x) {
        for (unsigned int y = 0; y < h; ++y) {
            unsigned int dx = x / factor;
            unsigned int dy = y / factor;

            if (dx >= width) dx = width - 1;
            if (dy >= height) dy = height - 1;

            cs225::HSLAPixel& p = getPixel(x,y);
            p = image_copy.getPixel(dx,dy);
        }
    }
}