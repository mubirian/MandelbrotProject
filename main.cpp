
// CISP 400 - Mandelbrot Project
// Author: Umar Abdusamadov
// Partner: Brian Mubiru

#include "ComplexPlane.h"
#include <iostream>

int main()
{
    // Get desktop resolution and set window dimensions
    int width = VideoMode::getDesktopMode().width / 2;
    int height = VideoMode::getDesktopMode().height / 2;

    // Create the SFML window
    RenderWindow window(
        VideoMode(width, height),
        "Mandelbrot Set",
        Style::Titlebar | Style::Close
    );

    window.setFramerateLimit(60);

    // Create the complex plane
    ComplexPlane complexPlane(width, height);

    // Load the font
    Font font;

    if (!font.loadFromFile("assets/DejaVuSans.ttf"))
    {
        cout << "Error loading font" << endl;
        return 1;
    }

    // Configure the on-screen text
    Text text;
    text.setFont(font);
    text.setCharacterSize(18);
    text.setFillColor(Color::White);
    text.setOutlineColor(Color::Black);
    text.setOutlineThickness(1.0f);
    text.setPosition(10, 10);

    // Main application loop
    while (window.isOpen())
    {
        // Handle input
        Event event;

        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
            {
                window.close();
            }

            if (event.type == Event::KeyPressed &&
                event.key.code == Keyboard::Escape)
            {
                window.close();
            }

            if (event.type == Event::MouseButtonPressed)
            {
                Vector2i mousePixel(
                    event.mouseButton.x,
                    event.mouseButton.y
                );

                if (event.mouseButton.button == Mouse::Left)
                {
                    complexPlane.setCenter(mousePixel);
                    complexPlane.zoomIn();
                }
                else if (event.mouseButton.button == Mouse::Right)
                {
                    complexPlane.setCenter(mousePixel);
                    complexPlane.zoomOut();
                }
            }

            if (event.type == Event::MouseMoved)
            {
                complexPlane.setMouseLocation(
                    Vector2i(event.mouseMove.x,
                             event.mouseMove.y)
                );
            }
        }

        if (!window.isOpen())
        {
            break;
        }

        // Update the fractal and coordinate display
        complexPlane.updateRender();
        complexPlane.setMouseLocation(Mouse::getPosition(window));
        complexPlane.loadText(text);

        // Draw the scene
        window.clear();
        window.draw(complexPlane);
        window.draw(text);
        window.display();
    }

    return 0;
}
