#ifndef _RTW_RTW_IMAGE_H_
#define _RTW_RTW_IMAGE_H_

#include <optional>
#include <span>
#include <string>
#include <vector>

class RtwImage {
public:
    static constexpr int COMPS_PER_PIXEL = 3;
    typedef std::span<const float, COMPS_PER_PIXEL> Pixel;

    RtwImage();
    RtwImage(const std::string &filename);

    bool load(const std::string &filename);
    inline int width() const { return m_image_width; }
    inline int height() const { return m_image_height; }
    std::optional<Pixel> pixelData(int x, int y) const;

private:
    std::vector<float> m_pixel_data;
    int m_image_width, m_image_height;
    int m_comps_per_scanline;
};

#endif
