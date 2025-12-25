#ifndef _RTW_RTW_IMAGE_H_
#define _RTW_RTW_IMAGE_H_

#include <string>
#include <vector>

class RtwImage {
public:
    RtwImage();
    RtwImage(std::string &filename);

    bool load(const std::string &filename);
    inline int width() const { return m_image_width; }
    inline int height() const { return m_image_height; }
    const unsigned char *pixelData(int x, int y) const;

private:
    const int BYTES_PER_PIXEL = 3;
    std::vector<float> m_fdata;
    std::vector<unsigned char> m_bdata;
    int m_image_width, m_image_height;
    int m_bytes_per_scanline;
};

#endif
