#include <SFML/Graphics.hpp>
#include <ctime>
#include <string>
#include <sstream>
#include <iomanip>
#include <vector>
#include <algorithm>
#include <iostream>
#include <cmath>
#include <cstdint> // <--- REQUIRED for std::uint8_t

#include "FontData.h"

// --- HELPERS ---
std::string getCurrentTime() {
    std::time_t t = std::time(nullptr);
    std::tm* now = std::localtime(&t);
    std::stringstream ss;
    ss << std::setfill('0') << std::setw(2) << now->tm_hour
       << std::setfill('0') << std::setw(2) << now->tm_min
       << std::setfill('0') << std::setw(2) << now->tm_sec;
    return ss.str();
}

std::string getCurrentDate() {
    std::time_t t = std::time(nullptr);
    std::tm* now = std::localtime(&t);
    char buffer[80];
    std::strftime(buffer, 80, "%A, %B %d, %Y", now);
    return std::string(buffer);
}

// --- ICON GENERATOR ---
void setAppIcon(sf::RenderWindow& window) {
    const unsigned int w = 32;
    const unsigned int h = 32;

    // FIX: Use std::uint8_t instead of sf::Uint8
    std::vector<std::uint8_t> pixels(w * h * 4, 0);

    for (unsigned int y = 0; y < h; ++y) {
        for (unsigned int x = 0; x < w; ++x) {
            unsigned int index = (y * w + x) * 4;

            float dx = x - 15.5f;
            float dy = y - 15.5f;
            float dist = std::sqrt(dx*dx + dy*dy);

            if (dist < 14.0f && dist > 10.0f) {
                pixels[index]     = 0;   // R
                pixels[index + 1] = 243; // G
                pixels[index + 2] = 255; // B
                pixels[index + 3] = 255; // Alpha
            }
            else if (dist < 4.0f) {
                pixels[index]     = 0;
                pixels[index + 1] = 243;
                pixels[index + 2] = 255;
                pixels[index + 3] = 255;
            }
        }
    }

    // Apply icon
    window.setIcon({w, h}, pixels.data());
}

void updateLayout(sf::Vector2u windowSize,
                  std::vector<sf::Text>& digits,
                  std::vector<sf::Text>& colons,
                  sf::Text& dateText) {

    float w = static_cast<float>(windowSize.x);
    float h = static_cast<float>(windowSize.y);

    float targetAspectRatio = 5.5f;

    float availableW = w * 0.9f;
    float availableH = h * 0.8f;

    float boxW, boxH;

    if (availableW / availableH > targetAspectRatio) {
        boxH = availableH;
        boxW = boxH * targetAspectRatio;
    } else {
        boxW = availableW;
        boxH = boxW / targetAspectRatio;
    }

    float boxStartX = (w - boxW) / 2.0f;
    float boxStartY = ((h - boxH) / 2.0f) - (h * 0.1f);

    unsigned int fontSize = static_cast<unsigned int>(boxH);
    if (fontSize < 10) fontSize = 10;

    float unitWidth = boxW / 7.0f;
    float digitSlotWidth = unitWidth;
    float colonSlotWidth = unitWidth * 0.5f;

    float currentX = boxStartX;

    for(int i = 0; i < 2; i++) {
        digits[i].setCharacterSize(fontSize);
        auto bounds = digits[i].getLocalBounds();
        float xOffset = (digitSlotWidth - bounds.size.x) / 2.0f;
        float yOffset = (boxH - bounds.size.y) / 2.0f;
        digits[i].setPosition({currentX + xOffset, boxStartY + yOffset - (boxH * 0.1f)});
        currentX += digitSlotWidth;
    }

    colons[0].setCharacterSize(fontSize);
    auto c1Bounds = colons[0].getLocalBounds();
    float c1Offset = (colonSlotWidth - c1Bounds.size.x) / 2.0f;
    float c1Y = (boxH - c1Bounds.size.y) / 2.0f;
    colons[0].setPosition({currentX + c1Offset, boxStartY + c1Y - (boxH * 0.2f)});
    currentX += colonSlotWidth;

    for(int i = 2; i < 4; i++) {
        digits[i].setCharacterSize(fontSize);
        auto bounds = digits[i].getLocalBounds();
        float xOffset = (digitSlotWidth - bounds.size.x) / 2.0f;
        float yOffset = (boxH - bounds.size.y) / 2.0f;
        digits[i].setPosition({currentX + xOffset, boxStartY + yOffset - (boxH * 0.1f)});
        currentX += digitSlotWidth;
    }

    colons[1].setCharacterSize(fontSize);
    auto c2Bounds = colons[1].getLocalBounds();
    float c2Offset = (colonSlotWidth - c2Bounds.size.x) / 2.0f;
    float c2Y = (boxH - c2Bounds.size.y) / 2.0f;
    colons[1].setPosition({currentX + c2Offset, boxStartY + c2Y - (boxH * 0.2f)});
    currentX += colonSlotWidth;

    for(int i = 4; i < 6; i++) {
        digits[i].setCharacterSize(fontSize);
        auto bounds = digits[i].getLocalBounds();
        float xOffset = (digitSlotWidth - bounds.size.x) / 2.0f;
        float yOffset = (boxH - bounds.size.y) / 2.0f;
        digits[i].setPosition({currentX + xOffset, boxStartY + yOffset - (boxH * 0.1f)});
        currentX += digitSlotWidth;
    }

    unsigned int dateSize = static_cast<unsigned int>(fontSize * 0.25f);
    if(dateSize < 10) dateSize = 10;

    dateText.setCharacterSize(dateSize);
    auto dBounds = dateText.getLocalBounds();
    float dateY = boxStartY + boxH + (boxH * 0.1f);
    dateText.setPosition({(w - dBounds.size.x) / 2.0f, dateY});
}

int main() {
    bool isFullscreen = false;
    sf::Vector2u windowedSize = {800u, 400u};

    sf::RenderWindow window(sf::VideoMode(windowedSize), "Digital Clock", sf::Style::Default, sf::State::Windowed);
    window.setFramerateLimit(60);

    setAppIcon(window);

    sf::Font font;
    if (!font.openFromMemory(font_data, font_length)) {
        return -1;
    }

    sf::Color ledColor(0, 243, 255);
    sf::Color bgColor(0, 0, 0);

    std::vector<sf::Text> digits;
    digits.reserve(6);
    for (int i = 0; i < 6; i++) {
        digits.emplace_back(font, "0", 100);
        digits[i].setFillColor(ledColor);
    }

    std::vector<sf::Text> colons;
    colons.reserve(2);
    for (int i = 0; i < 2; i++) {
        colons.emplace_back(font, ":", 100);
        colons[i].setFillColor(ledColor);
    }

    sf::Text dateText(font, "Loading...", 24);
    dateText.setFillColor(sf::Color(0, 243, 255, 200));

    updateLayout(window.getSize(), digits, colons, dateText);

    while (window.isOpen()) {
        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
            else if (const auto* resize = event->getIf<sf::Event::Resized>()) {
                sf::FloatRect visibleArea({0, 0}, {float(resize->size.x), float(resize->size.y)});
                window.setView(sf::View(visibleArea));

                if (!isFullscreen) {
                    windowedSize = resize->size;
                }
                updateLayout(resize->size, digits, colons, dateText);
            }
            else if (const auto* keyPress = event->getIf<sf::Event::KeyPressed>()) {
                if (keyPress->code == sf::Keyboard::Key::Enter && keyPress->alt) {
                    isFullscreen = !isFullscreen;

                    if (isFullscreen) {
                        sf::VideoMode desktop = sf::VideoMode::getDesktopMode();
                        window.create(desktop, "Digital Clock", sf::Style::None, sf::State::Fullscreen);
                    }
                    else {
                        window.create(sf::VideoMode(windowedSize), "Digital Clock", sf::Style::Default, sf::State::Windowed);
                    }

                    window.setFramerateLimit(60);
                    setAppIcon(window);
                    updateLayout(window.getSize(), digits, colons, dateText);
                }
                else if (keyPress->code == sf::Keyboard::Key::Escape) {
                    if (isFullscreen) {
                        isFullscreen = false;
                        window.create(sf::VideoMode(windowedSize), "Digital Clock", sf::Style::Default, sf::State::Windowed);

                        window.setFramerateLimit(60);
                        setAppIcon(window);
                        updateLayout(window.getSize(), digits, colons, dateText);
                    }
                }
            }
        }

        std::string timeStr = getCurrentTime();
        for (int i = 0; i < 6; i++) {
            digits[i].setString(timeStr.substr(i, 1));
        }
        dateText.setString(getCurrentDate());

        updateLayout(window.getSize(), digits, colons, dateText);

        window.clear(bgColor);
        for (auto& d : digits) window.draw(d);
        for (auto& c : colons) window.draw(c);
        window.draw(dateText);
        window.display();
    }

    return 0;
}
