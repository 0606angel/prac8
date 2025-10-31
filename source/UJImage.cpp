module;
#include <vector>
#include <string>
#include <stdexcept>

export module UJImage;

// Pixel structure definition
export struct Pixel {
    int r, g, b;
    
    Pixel() : r(0), g(0), b(0) {}
    Pixel(int red, int green, int blue) : r(red), g(green), b(blue) {}
};

// UJImage class definition
export class UJImage {
private:
    int width;
    int height;
    int maxValue;
    Pixel* pixels;  // Use raw array instead of vector
    size_t pixelCount;
    
public:
    // Constructor
    UJImage() : width(0), height(0), maxValue(255), pixels(nullptr), pixelCount(0) {}
    // Destructor - RAII: Manage resource lifetime
    ~UJImage() { delete[] pixels; }
    
    // Copy constructor - RAII: Proper resource management
    UJImage(const UJImage& other) : width(other.width), height(other.height), 
                                   maxValue(other.maxValue), pixels(nullptr), pixelCount(other.pixelCount) {
        if (other.pixels) {
            pixels = new Pixel[pixelCount];
            for (size_t i = 0; i < pixelCount; ++i) {
                pixels[i] = other.pixels[i];
            }
        }
    }
    
    // Assignment operator - RAII: Proper resource management
    UJImage& operator=(const UJImage& other) {
        if (this != &other) {
            delete[] pixels;
            
            width = other.width;
            height = other.height;
            maxValue = other.maxValue;
            pixelCount = other.pixelCount;
            
            if (other.pixels) {
                pixels = new Pixel[pixelCount];
                for (size_t i = 0; i < pixelCount; ++i) {
                    pixels[i] = other.pixels[i];
                }
            } else {
                pixels = nullptr;
            }
        }
        return *this;
    }
    
    // Getters
    int getWidth() const { return width; }
    int getHeight() const { return height; }
    int getMaxValue() const { return maxValue; }
    const Pixel* getPixels() const { return pixels; }
    size_t getPixelCount() const { return pixelCount; }
    
    // Setters with validation
    void setWidth(int w) { 
        if (w < 0) throw std::invalid_argument("Width cannot be negative");
        width = w; 
    }
    void setHeight(int h) { 
        if (h < 0) throw std::invalid_argument("Height cannot be negative");
        height = h; 
    }
    void setMaxValue(int mv) { 
        if (mv < 0 || mv > 255) throw std::invalid_argument("Max value must be between 0 and 255");
        maxValue = mv; 
    }
    void setPixels(const Pixel* p, size_t count);
    
    // Image processing methods
    void convertToGrayscale();
    void convertToBlackAndWhite();
    void invertColors();
};

// Set pixels with validation
void UJImage::setPixels(const Pixel* p, size_t count) {
    delete[] pixels;
    pixelCount = count;
    pixels = new Pixel[count];
    for (size_t i = 0; i < count; ++i) {
        // Validate pixel values - Requirement: Error handling (pixel values check)
        if (p[i].r < 0 || p[i].r > maxValue || 
            p[i].g < 0 || p[i].g > maxValue || 
            p[i].b < 0 || p[i].b > maxValue) {
            delete[] pixels;
            pixels = nullptr;
            throw std::invalid_argument("Pixel values out of range");
        }
        pixels[i] = p[i];
    }
}

// Convert image to grayscale
void UJImage::convertToGrayscale() {
    for (size_t i = 0; i < pixelCount; ++i) {
        int gray = (pixels[i].r + pixels[i].g + pixels[i].b) / 3;
        pixels[i].r = pixels[i].g = pixels[i].b = gray;
    }
}

// Convert image to black and white
void UJImage::convertToBlackAndWhite() {
    for (size_t i = 0; i < pixelCount; ++i) {
        int value = (pixels[i].r + pixels[i].g + pixels[i].b) / 3;
        int bw = value > 128 ? 255 : 0;
        pixels[i].r = pixels[i].g = pixels[i].b = bw;
    }
}

// Invert image colors
void UJImage::invertColors() {
    for (size_t i = 0; i < pixelCount; ++i) {
        pixels[i].r = maxValue - pixels[i].r;
        pixels[i].g = maxValue - pixels[i].g;
        pixels[i].b = maxValue - pixels[i].b;
    }
}