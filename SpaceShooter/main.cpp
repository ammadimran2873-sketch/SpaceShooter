#include <SFML/Graphics.hpp>
#include<iostream>
using namespace std;
using namespace sf;
int main()
{
	//---------------------------Initialize------------------------------------
	sf::ContextSettings settings;
	settings.antiAliasingLevel = 8;
	sf::RenderWindow window(sf::VideoMode({ 800, 600 }), "Starting SFML", sf::Style::Default, sf::State::Windowed, settings);;
	sf::CircleShape shape(100.f, 8);
	shape.setFillColor(sf::Color::Blue);
	shape.setPosition(sf::Vector2f(330.f, 400.f));

	sf::CircleShape circle(50.0f);
	circle.setFillColor(sf::Color::Blue);
	circle.setPosition(sf::Vector2f(256.0f, 89.0f));
	circle.setOutlineThickness(10.f);
	circle.setOutlineColor(sf::Color::Red);

	sf::RectangleShape rectangle(sf::Vector2f(100.f, 50.f));
	rectangle.setPosition(sf::Vector2f(10.f, 10.f));
	rectangle.setOrigin(sf::Vector2f(0.f, 0.f));
	//rectangle.setRotation(sf::degrees(90));
	rectangle.setFillColor(sf::Color::White);
	//rectangle.setOutlineThickness(4.f);
	//rectangle.setOutlineColor(sf::Color::White);
	//---------------------------Initialize------------------------------------


// Main GameLoop
	while (window.isOpen())
	{
		//---------------------------Update------------------------------------
			//where *event means "the sf::Event inside the optional."
		while (const optional event = window.pollEvent())
		{
			if (event->is<sf::Event::Closed>())
				window.close();
			//else if (const sf::Event::MouseMoved* mouse = event->getIf<sf::Event::MouseMoved>())
			// here we added const because getIf just alloweded to read data not modify 
			else if (const auto mouse = event->getIf<sf::Event::MouseMoved>())
				cout << mouse->position.x << ' ' << mouse->position.y << '\n';
			else if (const auto key = event->getIf<sf::Event::KeyPressed>())
				cout << static_cast<int>(key->scancode);
		}
		//---------------------------Update------------------------------------

		//----------------------------Draw-------------------------------------
		window.clear(sf::Color::Black);
		window.draw(circle);
		window.draw(rectangle);
		window.draw(shape);
		window.display();
		//----------------------------Draw-------------------------------------
	}
	return 0;
}