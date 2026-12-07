
#include "ComplexPlane.h"

ComplexPlane::ComplexPlane(int pixelWidth, int pixelHeight)
{
    m_pixel_size = {pixelWidth, pixelHeight};

    m_aspectRatio = static_cast<float>(pixelHeight)
                    / pixelWidth;

    m_plane_center = {0, 0};

    m_plane_size = {BASE_WIDTH,
                    BASE_HEIGHT * m_aspectRatio};

    m_mouseLocation = {0, 0};
    m_zoomCount = 0;
    m_state = State::CALCULATING;

    m_vArray.setPrimitiveType(Points);
    m_vArray.resize(pixelWidth * pixelHeight);
}

void ComplexPlane::draw(RenderTarget& target,
                        RenderStates states) const
{
    target.draw(m_vArray, states);
}

Vector2f ComplexPlane::mapPixelToCoords(Vector2i mousePixel)
{
    float x = (static_cast<float>(mousePixel.x)
              / m_pixel_size.x) * m_plane_size.x
              + m_plane_center.x - m_plane_size.x / 2.0f;

    float y = (1.0f - static_cast<float>(mousePixel.y)
              / m_pixel_size.y) * m_plane_size.y
              + m_plane_center.y - m_plane_size.y / 2.0f;

    return {x, y};
}
size_t ComplexPlane::countIterations(Vector2f coord)
{
    complex<double> c(coord.x, coord.y);
    complex<double> z(0.0, 0.0);

    size_t count = 0;

    while (norm(z) <= 4.0 && count < MAX_ITER)
    {
        z = z * z + c;
        count++;
    }

    return count;
}
void ComplexPlane::iterationsToRGB(size_t count,
                                 Uint8& r, Uint8& g, Uint8& b)
{
    if (count == MAX_ITER)
    {
        r = 0;
        g = 0;
        b = 0;
    }
    else if (count < 16)
    {
        r = count * 2;
        g = 20 + count * 8;
        b = 80 + count * 11;
    }
    else if (count < 32)
    {
        r = 32 + (count - 16) * 13;
        g = 148 + (count - 16) * 5;
        b = 245 - (count - 16) * 14;
    }
    else
    {
        r = 255;
        g = 225 - (count - 32) * 5;
        b = 25;
    }
}
void ComplexPlane::updateRender()
{
    if (m_state == State::CALCULATING)
    {
        for (int i = 0; i < m_pixel_size.y; i++)
        {
            for (int j = 0; j < m_pixel_size.x; j++)
            {
                int index = j + i * m_pixel_size.x;

                m_vArray[index].position = {
                    static_cast<float>(j),
                    static_cast<float>(i)
                };

                Vector2f coord = mapPixelToCoords({j, i});

                size_t count = countIterations(coord);

                Uint8 r, g, b;

                iterationsToRGB(count, r, g, b);

                m_vArray[index].color = {r, g, b};
            }
        }

        m_state = State::DISPLAYING;
    }
}
void ComplexPlane::zoomIn()
{
    m_zoomCount++;

    float x = BASE_WIDTH * pow(BASE_ZOOM, m_zoomCount);
    float y = BASE_HEIGHT * m_aspectRatio
              * pow(BASE_ZOOM, m_zoomCount);

    m_plane_size = {x, y};

    m_state = State::CALCULATING;
}
void ComplexPlane::zoomOut()
{
    m_zoomCount--;

    float x = BASE_WIDTH * pow(BASE_ZOOM, m_zoomCount);
    float y = BASE_HEIGHT * m_aspectRatio
              * pow(BASE_ZOOM, m_zoomCount);

    m_plane_size = {x, y};

    m_state = State::CALCULATING;
}
void ComplexPlane::setCenter(Vector2i mousePixel)
{
    m_plane_center = mapPixelToCoords(mousePixel);

    m_state = State::CALCULATING;
}
void ComplexPlane::setMouseLocation(Vector2i mousePixel)
{
    m_mouseLocation = mapPixelToCoords(mousePixel);
}
