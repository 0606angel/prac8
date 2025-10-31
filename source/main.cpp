#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <vector>
#include <filesystem>


import UJImage;

// Enum for export modes - Required for exportImage function
enum class ExportMode { PBM, PGM, PPM };

// Function to load image from file - Required function implementation
bool loadImage(UJImage& image, const std::string& filePath) {
    // Open file - RAII requirement (file connection management)
    std::ifstream inFile(filePath);
    // Check if file opened successfully - Requirement: Checking if files open successfully
    if (!inFile.is_open()) {
        std::cerr << "Error: Could not open file " << filePath << std::endl;
        return false;
    }

    // Read magic number - Requirement: Error handling (magic number check)
    std::string magicNumber;
    inFile >> magicNumber;
    
    // Validate magic number - Requirement: Only PPM format supported
    if (magicNumber != "P3") {
        std::cerr << "Error: Only PPM (P3) format is supported" << std::endl;
        inFile.close(); // RAII: Close file connection
        return false;
    }

    // Read image dimensions and max value
    int width, height, maxVal;
    inFile >> width >> height >> maxVal;
    
    // Validate max value - Requirement: Error handling (max intensity check)
    if (maxVal != 255) {
        std::cerr << "Error: Only 8-bit PPM files are supported" << std::endl;
        inFile.close(); // RAII: Close file connection
        return false;
    }

    // Set image properties
    image.setWidth(width);
    image.setHeight(height);
    image.setMaxValue(maxVal);
    
    // Read pixel data
    std::vector<Pixel> pixels;
    pixels.reserve(width * height);
    
    for (int i = 0; i < width * height; ++i) {
        int r, g, b;
        // Read pixel values
        if (!(inFile >> r >> g >> b)) {
            std::cerr << "Error: Failed to read pixel data" << std::endl;
            inFile.close(); // RAII: Close file connection
            return false;
        }
        
        // Validate pixel values - Requirement: Error handling (pixel values check)
        if (r < 0 || r > maxVal || g < 0 || g > maxVal || b < 0 || b > maxVal) {
            std::cerr << "Error: Invalid pixel value" << std::endl;
            inFile.close(); // RAII: Close file connection
            return false;
        }
        
        pixels.emplace_back(r, g, b);
    }
    
    // Set pixels in image
    image.setPixels(pixels.data(), pixels.size());
    inFile.close(); // RAII: Close file connection
    std::cout << "Loaded image: " << width << "x" << height << std::endl;
    return true;
}

// Function to export image to file - Required function implementation
bool exportImage(const UJImage& image, ExportMode mode, const std::string& folderPath) {
    // Create directory if it doesn't exist
    std::filesystem::create_directory(folderPath);
    
    std::string fileName;
    std::string magicNumber;
    
    // Determine file name and magic number based on export mode
    switch (mode) {
        case ExportMode::PBM:
            fileName = "image.pbm"; // Requirement: Create image.pbm
            magicNumber = "P1";     // Requirement: P1 PBM format
            break;
        case ExportMode::PGM:
            fileName = "image.pgm"; // Requirement: Create image.pgm
            magicNumber = "P2";     // Requirement: P2 PGM format
            break;
        case ExportMode::PPM:
            fileName = "image.ppm"; // Requirement: Create image.ppm
            magicNumber = "P3";     // Requirement: P3 PPM format
            break;
    }
    
    // Create full file path
    std::string fullPath = folderPath + "/" + fileName;
    // Open output file - RAII requirement
    std::ofstream outFile(fullPath);
    // Check if file opened successfully - Requirement: Checking if files open successfully
    if (!outFile.is_open()) {
        std::cerr << "Error: Could not create file " << fullPath << std::endl;
        return false;
    }
    
    // Write header information
    outFile << magicNumber << "\n";
    outFile << image.getWidth() << " " << image.getHeight() << "\n";
    
    // Write max value for PGM and PPM formats
    if (mode != ExportMode::PBM) {
        outFile << image.getMaxValue() << "\n";
    }
    
    // Get pixel data
    const Pixel* pixels = image.getPixels();
    
    // Write pixel data in appropriate format
    for (int y = 0; y < image.getHeight(); y++) {
        for (int x = 0; x < image.getWidth(); x++) {
            const Pixel& p = pixels[y * image.getWidth() + x];
            
            // Convert to appropriate format based on export mode
            if (mode == ExportMode::PBM) {
                // Convert to black and white - Requirement: P1 format conversion
                int value = (p.r + p.g + p.b) / 3;
                outFile << (value > 128 ? "1 " : "0 ");
            } else if (mode == ExportMode::PGM) {
                // Convert to grayscale - Requirement: P2 format conversion
                int value = (p.r + p.g + p.b) / 3;
                outFile << value << " ";
            } else {
                // Keep as RGB - Requirement: P3 format
                outFile << p.r << " " << p.g << " " << p.b << " ";
            }
        }
        outFile << "\n";
    }
    
    outFile.close(); // RAII: Close file connection
    std::cout << "Image exported to " << fullPath << std::endl;
    return true;
}

// Bonus: Overloaded stream extraction operator for UJImage
std::ifstream& operator>>(std::ifstream& in, UJImage& image) {
    std::string magicNumber;
    in >> magicNumber;
    
    // Validate magic number
    if (magicNumber != "P3") {
        in.setstate(std::ios::failbit);
        return in;
    }

    int width, height, maxVal;
    in >> width >> height >> maxVal;
    
    // Validate max value
    if (maxVal != 255) {
        in.setstate(std::ios::failbit);
        return in;
    }

    // Set image properties
    image.setWidth(width);
    image.setHeight(height);
    image.setMaxValue(maxVal);
    
    // Read pixel data
    std::vector<Pixel> pixels;
    pixels.reserve(width * height);
    
    for (int i = 0; i < width * height; ++i) {
        int r, g, b;
        in >> r >> g >> b;
        
        // Validate pixel values
        if (r < 0 || r > maxVal || g < 0 || g > maxVal || b < 0 || b > maxVal) {
            in.setstate(std::ios::failbit);
            return in;
        }
        
        pixels.emplace_back(r, g, b);
    }
    
    // Set pixels in image
    image.setPixels(pixels.data(), pixels.size());
    return in;
}

// Bonus: Overloaded stream insertion operator for UJImage
std::ofstream& operator<<(std::ofstream& out, const std::pair<const UJImage&, ExportMode>& imageData) {
    const UJImage& image = imageData.first;
    ExportMode mode = imageData.second;
    
    // Write appropriate magic number based on export mode
    switch (mode) {
        case ExportMode::PBM:
            out << "P1\n"; // PBM format
            break;
        case ExportMode::PGM:
            out << "P2\n"; // PGM format
            break;
        case ExportMode::PPM:
            out << "P3\n"; // PPM format
            break;
    }
    
    // Write image dimensions
    out << image.getWidth() << " " << image.getHeight() << "\n";
    
    // Write max value for PGM and PPM formats
    if (mode != ExportMode::PBM) {
        out << image.getMaxValue() << "\n";
    }
    
    // Get pixel data
    const Pixel* pixels = image.getPixels();
    
    // Write pixel data in appropriate format
    for (int y = 0; y < image.getHeight(); ++y) {
        for (int x = 0; x < image.getWidth(); ++x) {
            const Pixel& p = pixels[y * image.getWidth() + x];
            
            // Convert to appropriate format based on export mode
            if (mode == ExportMode::PBM) {
                int value = (p.r + p.g + p.b) / 3;
                out << (value > 128 ? "1 " : "0 ");
            } else if (mode == ExportMode::PGM) {
                int value = (p.r + p.g + p.b) / 3;
                out << value << " ";
            } else {
                out << p.r << " " << p.g << " " << p.b << " ";
            }
        }
        out << "\n";
    }
    
    return out;
}

int main() {
    UJImage image;
    
    // Create a simple test image programmatically
    std::cout << "Creating test image..." << std::endl;
    
    // Create a 2x2 test image
    Pixel testPixels[] = {
        Pixel(255, 0, 0),    // Red
        Pixel(0, 255, 0),    // Green
        Pixel(0, 0, 255),    // Blue
        Pixel(255, 255, 255) // White
    };
    
    // Set image properties
    image.setWidth(2);
    image.setHeight(2);
    image.setMaxValue(255);
    image.setPixels(testPixels, 4);
    
    // Create output directory
    std::filesystem::create_directory("output");
    
    // Export images using the exportImage function
    std::cout << "Exporting images..." << std::endl;
    if (!exportImage(image, ExportMode::PPM, "output")) {
        std::cerr << "Failed to export PPM image" << std::endl;
        return 1;
    }
    if (!exportImage(image, ExportMode::PGM, "output")) {
        std::cerr << "Failed to export PGM image" << std::endl;
        return 1;
    }
    if (!exportImage(image, ExportMode::PBM, "output")) {
        std::cerr << "Failed to export PBM image" << std::endl;
        return 1;
    }
    
    // Bonus: Export using overloaded operators
    std::cout << "Exporting images using overloaded operators..." << std::endl;
    std::ofstream ppmFile("output/image_operator.ppm");
    if (ppmFile) {
        ppmFile << std::make_pair(image, ExportMode::PPM);
        ppmFile.close();
        
    }
    
    std::ofstream pgmFile("output/image_operator.pgm");
    if (pgmFile) {
        pgmFile << std::make_pair(image, ExportMode::PGM);
        pgmFile.close();
        
    }
    
    std::ofstream pbmFile("output/image_operator.pbm");
    if (pbmFile) {
        pbmFile << std::make_pair(image, ExportMode::PBM);
        pbmFile.close();
        
		
    }
    
    std::cout << "All images created successfully!" << std::endl;
    
    
    return 0;
}