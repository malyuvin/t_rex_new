#include <SFML/Graphics.hpp>

int main()
{

	sf::RenderWindow window( sf::VideoMode( { 200, 200 } ), "SFML works!" );
	window.setVerticalSyncEnabled(true);
	// sf::CircleShape shape( 100.f );
	// shape.setFillColor( sf::Color::Red);
	//---------------------------------
	sf::Texture texture;
	texture.loadFromFile("walk.png");

	sf::Sprite sprite(texture);

	sf::Clock clock;
	
	int frame = 0;
	const int frameWidth = 256;
	const int frameHeight = 256;



	//---------------------------------
	while ( window.isOpen() )
	{
		while ( const std::optional event = window.pollEvent() )
		{
			if ( event->is<sf::Event::Closed>() )
				window.close();
		}

		if (clock.getElapsedTime().asMilliseconds() > 200)
		{
			frame = (frame + 1) % 4;

			sprite.setTextureRect(
				sf::IntRect(
					{frame * frameWidth, 0},
					{frameWidth, frameHeight}
				)
			);

			clock.restart();
		}

		window.clear();
		window.draw(sprite);
		window.display();
	}
}
