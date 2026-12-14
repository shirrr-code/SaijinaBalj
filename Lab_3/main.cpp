#include <SFML/Graphics.hpp>

int main() {
    sf::RenderWindow window(sf::VideoMode(400, 400), "Lab 3");

    const int cellSize = 40;
    const int gridSize = 10;

    // ћассив дл€ хранени€ €чеек
    sf::RectangleShape cells[gridSize][gridSize];

    // »нициализируем €чейки вложенными циклами
    for (int i = 0; i < gridSize; ++i)
    {
        for (int j = 0; j < gridSize; ++j)
        {
            cells[i][j].setSize(sf::Vector2f(cellSize - 2, cellSize - 2)); // размер €чейки
            cells[i][j].setPosition(i * cellSize + 1, j * cellSize + 1);   // позици€ из индексов

            if (i + j < 5)
                cells[i][j].setFillColor(sf::Color::Green);  // зелЄный треугольник
            else
                cells[i][j].setFillColor(sf::Color::White);  // остальные белые

            cells[i][j].setOutlineColor(sf::Color::Black);   // цвет границы
            cells[i][j].setOutlineThickness(1);
        }
    }

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        window.clear(sf::Color::White);
        for (int i = 0; i < gridSize; ++i)
        {
            for (int j = 0; j < gridSize; ++j)
            {
                window.draw(cells[i][j]);
            }
        }
        window.display();
    }
    return 0;
}