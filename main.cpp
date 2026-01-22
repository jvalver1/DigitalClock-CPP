#include <SFML/Graphics.hpp>
#include <ctime>
#include <string>
#include <sstream>
#include <iomanip>
#include <vector>
#include <algorithm>
#include <iostream>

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

void updateLayout(sf::Vector2u windowSize,
                  std::vector<sf::Text>& digits,
                  std::vector<sf::Text>& colons,
                  sf::Text& dateText) {

    float w = static_cast<float>(windowSize.x);
    float h = static_cast<float>(windowSize.y);

    // 1. VIRTUAL BOX LOGIC
    // Aspect Ratio 5.5 keeps the digits nicely spaced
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

    // Vertical Adjustment: Move up by 10% of window height
    float boxStartY = ((h - boxH) / 2.0f) - (h * 0.1f);

    // 2. FONT SIZE
    unsigned int fontSize = static_cast<unsigned int>(boxH);
    if (fontSize < 10) fontSize = 10;

    // 3. SLOT MATH
    float unitWidth = boxW / 7.0f;
    float digitSlotWidth = unitWidth;
    float colonSlotWidth = unitWidth * 0.5f;

    // 4. POSITION DIGITS
    float currentX = boxStartX;

    // H1, H2
    for(int i = 0; i < 2; i++) {
        digits[i].setCharacterSize(fontSize);
        auto bounds = digits[i].getLocalBounds();
        float xOffset = (digitSlotWidth - bounds.size.x) / 2.0f;
        float yOffset = (boxH - bounds.size.y) / 2.0f;
        digits[i].setPosition({currentX + xOffset, boxStartY + yOffset - (boxH * 0.1f)});
        currentX += digitSlotWidth;
    }

    // Colon 1
    colons[0].setCharacterSize(fontSize);
    auto c1Bounds = colons[0].getLocalBounds();
    float c1Offset = (colonSlotWidth - c1Bounds.size.x) / 2.0f;
    float c1Y = (boxH - c1Bounds.size.y) / 2.0f;
    colons[0].setPosition({currentX + c1Offset, boxStartY + c1Y - (boxH * 0.2f)});
    currentX += colonSlotWidth;

    // M1, M2
    for(int i = 2; i < 4; i++) {
        digits[i].setCharacterSize(fontSize);
        auto bounds = digits[i].getLocalBounds();
        float xOffset = (digitSlotWidth - bounds.size.x) / 2.0f;
        float yOffset = (boxH - bounds.size.y) / 2.0f;
        digits[i].setPosition({currentX + xOffset, boxStartY + yOffset - (boxH * 0.1f)});
        currentX += digitSlotWidth;
    }

    // Colon 2
    colons[1].setCharacterSize(fontSize);
    auto c2Bounds = colons[1].getLocalBounds();
    float c2Offset = (colonSlotWidth - c2Bounds.size.x) / 2.0f;
    float c2Y = (boxH - c2Bounds.size.y) / 2.0f;
    colons[1].setPosition({currentX + c2Offset, boxStartY + c2Y - (boxH * 0.2f)});
    currentX += colonSlotWidth;

    // S1, S2
    for(int i = 4; i < 6; i++) {
        digits[i].setCharacterSize(fontSize);
        auto bounds = digits[i].getLocalBounds();
        float xOffset = (digitSlotWidth - bounds.size.x) / 2.0f;
        float yOffset = (boxH - bounds.size.y) / 2.0f;
        digits[i].setPosition({currentX + xOffset, boxStartY + yOffset - (boxH * 0.1f)});
        currentX += digitSlotWidth;
    }

    // 5. DATE POSITION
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

    // Initial Creation (Windowed)
    sf::RenderWindow window(sf::VideoMode(windowedSize), "Digital Clock", sf::Style::Default, sf::State::Windowed);
    window.setFramerateLimit(60);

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

    // Initial Layout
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
            // --- INPUT HANDLING ---
            else if (const auto* keyPress = event->getIf<sf::Event::KeyPressed>()) {

                // Toggle Fullscreen (Alt + Enter)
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
                    updateLayout(window.getSize(), digits, colons, dateText);
                }

                // Exit Fullscreen (ESC)
                else if (keyPress->code == sf::Keyboard::Key::Escape) {
                    if (isFullscreen) {
                        isFullscreen = false;
                        window.create(sf::VideoMode(windowedSize), "Digital Clock", sf::Style::Default, sf::State::Windowed);
                        window.setFramerateLimit(60);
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

        // Update layout every frame to ensure centering
        updateLayout(window.getSize(), digits, colons, dateText);

        window.clear(bgColor);
        for (auto& d : digits) window.draw(d);
        for (auto& c : colons) window.draw(c);
        window.draw(dateText);
        window.display();
    }

    return 0;
}
