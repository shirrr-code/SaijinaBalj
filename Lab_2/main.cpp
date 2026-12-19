#include <SFML/Graphics.hpp>
#include <functional>
#include <cmath>

// Ôóíêöèÿ äëÿ îòðèñîâêè ãðàôèêà
void drawGraph(sf::RenderWindow& window, std::function<float(float)> func, float xMin, float xMax, float scaleX, float scaleY, sf::Color color) {
    sf::VertexArray graph(sf::LinesStrip);

    for (float x = xMin; x <= xMax; x += 0.1f) {
        float y = func(x); // Âû÷èñëåíèå çíà÷åíèÿ ôóíêöèè

        // Ïðåîáðàçîâàíèå êîîðäèíàò â ýêðàííûå
        float screenX = 400 + x * scaleX;
        float screenY = 300 - y * scaleY;

        // Äîáàâëåíèå òî÷êè â ìàññèâ âåðøèí
        graph.append(sf::Vertex(sf::Vector2f(screenX, screenY), color));
    }

    window.draw(graph);
}

int main() {
    // Ñîçäàíèå îêíà
    sf::RenderWindow window(sf::VideoMode(800, 600), "Lab 2");

    // Ïîëüçîâàòåëüñêàÿ òî÷êà
    sf::CircleShape userPoint(5); // Ðàäèóñ 5 ïèêñåëåé
    userPoint.setFillColor(sf::Color::Red);
    bool userPointExists = false;

    // 1 _ Çàãðóçêà øðèôòà
    sf::Font font;
    if (!font.loadFromFile("arial.ttf")) {
        return -1; // åñëè øðèôò íå çàãðóçèëñÿ - âûõîäèì
    }

    // 2 _ Òåêñò äëÿ êîîðäèíàò òî÷êè
    sf::Text coordinatesText;
    coordinatesText.setFont(font);
    coordinatesText.setCharacterSize(20);
    coordinatesText.setPosition(10, 10);
    coordinatesText.setFillColor(sf::Color::White);

    // Îñè X è Y
    sf::VertexArray xAxis(sf::Lines, 2);
    xAxis[0].position = sf::Vector2f(50, 300);
    xAxis[0].color = sf::Color::White;
    xAxis[1].position = sf::Vector2f(750, 300);
    xAxis[1].color = sf::Color::White;

    sf::VertexArray yAxis(sf::Lines, 2);
    yAxis[0].position = sf::Vector2f(400, 50);
    yAxis[0].color = sf::Color::White;
    yAxis[1].position = sf::Vector2f(400, 550);
    yAxis[1].color = sf::Color::White;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            // Ïðîâåðêà êëèêà ìûøüþ
            if (event.type == sf::Event::MouseButtonPressed) {
                if (event.mouseButton.button == sf::Mouse::Left) {
                    // Ïîëó÷åíèå ïîçèöèè êëèêà
                    sf::Vector2i mousePos = sf::Mouse::getPosition(window);

                    // Ïåðåâîä ýêðàííûõ êîîðäèíàò â "ìàòåìàòè÷åñêèå" (ìàñøòàá 30 ïî îáåèì îñÿì)
                    float mathX = (mousePos.x - 400) / 30.0f;
                    float mathY = -(mousePos.y - 300) / 30.0f;

                    // Óñòàíîâêà íîâîé ïîëüçîâàòåëüñêîé òî÷êè
                    userPoint.setPosition(mousePos.x - userPoint.getRadius(), mousePos.y - userPoint.getRadius());
                    userPointExists = true;

                    std::string zone = "Border";
                    float yLine = mathX + 2; // çíà÷åíèå ïðÿìîé y = x + 2 â ýòîé òî÷êå

                    if (mathY > 2 && mathY > yLine) {
                        zone = "1";
                    }
                    else if (mathY < 2 && mathY > yLine) {
                        zone = "2";
                    }
                    else if (mathY < 2 && mathY < yLine) {
                        zone = "3";
                    }
                    else if (mathY > 2 && mathY < yLine) {
                        zone = "4";
                    }

                    // Îáíîâëåíèå òåêñòà
                    coordinatesText.setString("Coordinates: (" + std::to_string(mathX) + ", "
                        + std::to_string(mathY) + ")  Zone: " + zone);
                }
            }
        }

        // 4 _ Î÷èñòêà ýêðàíà
        window.clear(sf::Color::Black);

        // Îòðèñîâêà îñåé
        window.draw(xAxis);
        window.draw(yAxis);

        // 5 _ Ãðàôèê y1 = x + 2
        drawGraph(window, [](float x) { return x + 2; }, -10, 10, 30, 30, sf::Color::Red);

        // 5 _ Ãðàôèê y2 = 2
        drawGraph(window, [](float x) { return 2.0f; }, -10, 10, 30, 30, sf::Color::Blue);

        // Îòðèñîâêà ïîëüçîâàòåëüñêîé òî÷êè
        if (userPointExists) {
            window.draw(userPoint);
            window.draw(coordinatesText);
        }

        window.display();
    }

    return 0;
}
