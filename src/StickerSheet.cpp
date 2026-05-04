#include "StickerSheet.h"

/**
* Add any constructors/destructors you may need based on your
* class design for StickerSheet.
*/

/**
* Initializes this StickerSheet with a deep copy of the base picture.
*
* @param picture The base picture to use in the StickerSheet
*/
StickerSheet::StickerSheet(const Image& picture) {
    unsigned int width = picture.width();
    unsigned int height = picture.height();

    Image* image = new Image(width, height);

    for (unsigned int x = 0; x < width; ++x) {
        for (unsigned int y = 0; y < height; ++y) {
            cs225::HSLAPixel& p = image->getPixel(x,y);
            p = picture.getPixel(x,y);
        }
    }

    image_ = image;
}

/**
* Copy Constructor
* Deep copy of image_
* and stickers_ and positions_ vectors
* @param other The StickerSheet to be copied
*/
StickerSheet::StickerSheet(StickerSheet const & other) {
    _copy(other);
}

/** 
* Destructor to delete image_ on heap
*/
StickerSheet::~StickerSheet() {
    delete image_;
    image_ = nullptr;
}

/**
* Copy Constructor
* Deep copy of image_
* and stickers_ and positions_ vectors
* @param other The StickerSheet to be copied
*/
StickerSheet const & StickerSheet::operator= (StickerSheet const & other) {
    if (this == &other) {
        return *this;
    }

    // Free up memory and clearing vectors
    delete image_;
    stickers_.clear();
    positions_.clear();

    // Copying data from other to this
    _copy(other);

    return *this;
}

/**
* Adds a `sticker` to the StickerSheet, so that the top-left of the sticker's
* `Image` is at `(x, y)` on the StickerSheet.
*
* The sticker must be added to the lowest possible layer available.
*
* If all available layers have been filled, a new layer must be added above
* all existing layers.
*
* @param sticker The Image of the sticker.
* @param x The x location of the sticker on the StickerSheet
* @param y The y location of the sticker on the StickerSheet
*
* @return The zero-based layer index the sticker was added to.
*/
int StickerSheet::addSticker(Image& sticker, int x, int y) {
    int idx = stickers_.size();
    stickers_.push_back(&sticker);
    positions_.push_back({x,y});
    return idx;
}

/**
* Adds a `sticker` to the StickerSheet at layer `layer`, so that the top-left
* of the sticker's `Image` is at `(x, y)` on the StickerSheet. If there is already
* a sticker at `layer` it should be replaced and if `layer` is beyond the top of the
* existing layers, add a new layer on top.
*
* @param sticker The Image of the sticker.
* @param layer The layer where the sticker is to be placed.
* @param x The x location of the sticker on the StickerSheet
* @param y The y location of the sticker on the StickerSheet
*
* @return The zero-based layer index the sticker was added to.
*/
int StickerSheet::setStickerAtLayer(Image& sticker, unsigned layer, int x, int y) {
    unsigned int idx = layer;
    if (idx > stickers_.size()) {
        idx = stickers_.size();
        addSticker(sticker, x, y);
    } else {
        if (idx < 0) idx = 0;
        Image*& prev_sticker = stickers_[idx];
        prev_sticker = &sticker;
        std::pair<int,int>& prev_pair = positions_[idx];
        prev_pair = {x,y};
    }

    return idx;
}

/**
* Changes the x and y coordinates of the Image in the specified layer.
*
* If the layer is invalid or does not contain a sticker, this function
* must return false. Otherwise, this function returns true.
*
* @param index Zero-based layer index of the sticker.
* @param x The new x location of the sticker on the StickerSheet
* @param y The new y location of the sticker on the StickerSheet
*
* @return `true` if the translate was successful; otherwise `false`.
*/
bool StickerSheet::translate(unsigned index, int x, int y) {
    try {
        positions_.at(index) = {x,y};
    } catch (std::exception e) {
        return false;
    }
    return true;
}

/**
* Removes the sticker at the given zero-based layer index. Make sure that the
* other stickers don't change order.
*
* @param index The layer in which to delete the png
*/
void StickerSheet::removeSticker(unsigned index) {
    stickers_.erase(stickers_.begin() + index);
    positions_.erase(positions_.begin() + index);
}

/**
* Returns a pointer to the sticker at the specified index,
* not a copy of it. That way, the user can modify the Image.
*
* If the index is invalid, return NULL.
*
* @param index The layer in which to get the sticker.
*
* @return A pointer to a specific Image in the StickerSheet
*/
Image* StickerSheet::getSticker(unsigned index) {
    if (index >= stickers_.size() || index < 0) return NULL;
    return stickers_[index];
}

/**
* Returns the total number of layers available on the Stickersheet.
*
* @return The total number of layers
*/
int StickerSheet::layers() const {
    return positions_.size();
}

/**
* Renders the whole StickerSheet on one Image and returns that Image.
*
* The base picture is drawn first and then each sticker is drawn in order
* starting with layer zero (0), then layer one (1), and so on.
*
* If a pixel's alpha channel in a sticker is zero (0), no pixel is drawn
* for that sticker at that pixel. If the alpha channel is non-zero, a
* pixel is drawn. (Alpha blending is awesome, but not required.)
*
* The returned image always includes the full contents of the picture and
* all stickers. It should expand in each corresponding direction if
* stickers go beyond the edge of the picture.
*
* @return An Image object representing the drawn scene
*/
Image StickerSheet::render() const {
    if (stickers_.size() == 0) {
        return *image_;
    }

    // Create output with proper width and height
    // (Consider all stickers outside of image_ w and h)
    unsigned int width = image_->width();
    unsigned int height = image_->height();
    // We save the following to use when adding image_ to output
    int left = 0;
    int right = width;
    int top = 0;
    int bottom = height;
    for (unsigned int i = 0; i < stickers_.size(); ++i) {
        if (positions_[i].first < left) {
            left = positions_[i].first;
        }
        if (positions_[i].first + (int)stickers_[i]->width() > right) {
            right = positions_[i].first + stickers_[i]->width();
        }
        if (positions_[i].second < top) {
            top = positions_[i].second;
        }
        if (positions_[i].second + (int)stickers_[i]->height() > bottom) {
            bottom = positions_[i].second + stickers_[i]->height();
        }
    }
    width = right - left;
    height = bottom - top;
    Image output(width, height);

    // Draw original image:
    for (unsigned int x = 0; x < image_->width(); ++x) {
        for (unsigned int y = 0; y < image_->height(); ++y) {
            // Draw pixel
            cs225::HSLAPixel& output_pixel = output.getPixel(x - left,y - top);
            cs225::HSLAPixel sticker_pixel = image_->getPixel(x, y);
            output_pixel = sticker_pixel;
        }
    }

    // Draw each sticker iteratively (Alpha blending currently unimplemented):
    
    for (unsigned int i = 0; i < stickers_.size(); ++i) {
        width = stickers_[i]->width();
        height = stickers_[i]->height();

        for (unsigned int x = 0; x < width; ++x) {
            for (unsigned int y = 0; y < height; ++y) {
                // Draw pixel if alpha != 0
                if (stickers_[i]->getPixel(x,y).a != 0.0) {
                    cs225::HSLAPixel& output_pixel = output.getPixel(positions_[i].first + x - left,positions_[i].second + y - top);
                    output_pixel = stickers_[i]->getPixel(x,y);
                }
            }
        }
    }

    // return image with stickers applied
    return output;
}

void StickerSheet::_copy(StickerSheet const & other) {
    if (other.image_ == nullptr) {
        image_ = nullptr;
    } else {
        unsigned int width = other.image_->width();
        unsigned int height = other.image_->height();
        
        Image* image = new Image(width, height);

        for (unsigned int x = 0; x < width; ++x) {
            for (unsigned int y = 0; y < height; ++y) {
                cs225::HSLAPixel& p = image->getPixel(x,y);
                p = other.image_->getPixel(x,y);
            }
        }

        image_ = image;
    }

    for (unsigned int i = 0; i < other.stickers_.size(); ++i) {
        stickers_.push_back(other.stickers_[i]);
        positions_.push_back(other.positions_[i]);
    }
}