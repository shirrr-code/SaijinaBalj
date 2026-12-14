#include <SFML/Graphics.hpp>
#include <functional>
#include <cmath>

// Функция для отрисовки графика
void drawGraph(sf::RenderWindow& window, std::function<float(float)> func, float xMin, float xMax, float scaleX, float scaleY, sf::Color color) {
    sf::VertexArray graph(sf::LinesStrip);

    for (float x = xMin; x <= xMax; x += 0.1f) {
        float y = func(x); // Вычисление значения функции

        // Преобразование координат в экранные
        float screenX = 400 + x * scaleX;
        float screenY = 300 - y * scaleY;

        // Добавление точки в массив вершин
        graph.append(sf::Vertex(sf::Vector2f(screenX, screenY), color));
    }

    window.draw(graph);
}

int main() {
    // Создание окна
    sf::RenderWindow window(sf::VideoMode(800, 600), "Lab 2");

    // Пользовательская точка
    sf::CircleShape userPoint(5); // Радиус 5 пикселей
    userPoint.setFillColor(sf::Color::Red);
    bool userPointExists = false;

    // 1 _ Загрузка шрифта
    sf::Font font;
    if (!font.loadFromFile("C:/Windows/Fonts/arial.ttf")) {
        return -1; // если шрифт не загрузился - выходим
    }

    // 2 _ Текст для координат точки
    sf::Text coordinatesText;
    coordinatesText.setFont(font);
    coordinatesText.setCharacterSize(20);
    coordinatesText.setPosition(10, 10);
    coordinatesText.setFillColor(sf::Color::White);

    // Оси X и Y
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

            // Проверка клика мышью
            if (event.type == sf::Event::MouseButtonPressed) {
                if (event.mouseButton.button == sf::Mouse::Left) {
                    // Получение позиции клика
                    sf::Vector2i mousePos = sf::Mouse::getPosition(window);

                    // Перевод экранных координат в "математические" (масштаб 30 по обеим осям)
                    float mathX = (mousePos.x - 400) / 30.0f;
                    float mathY = -(mousePos.y - 300) / 30.0f;

                    // Установка новой пользовательской точки
                    userPoint.setPosition(mousePos.x - userPoint.getRadius(), mousePos.y - userPoint.getRadius());
                    userPointExists = true;

                    std::string zone = "Border";
                    float yLine = mathX + 2; // значение прямой y = x + 2 в этой точке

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

                    // Обновление текста
                    coordinatesText.setString("Coordinates: (" + std::to_string(mathX) + ", "
                        + std::to_string(mathY) + ")  Zone: " + zone);
                }
            }
        }

        // 4 _ Очистка экрана
        window.clear(sf::Color::Black);

        // Отрисовка осей
        window.draw(xAxis);
        window.draw(yAxis);

        // 5 _ График y1 = x + 2
        drawGraph(window, [](float x) { return x + 2; }, -10, 10, 30, 30, sf::Color::Red);

        // 5 _ График y2 = 2
        drawGraph(window, [](float x) { return 2.0f; }, -10, 10, 30, 30, sf::Color::Blue);

        // Отрисовка пользовательской точки
        if (userPointExists) {
            window.draw(userPoint);
            window.draw(coordinatesText);
        }

        window.display();
    }

    return 0;
}