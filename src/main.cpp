#include <SFML/Graphics.hpp>

int main()
{

	sf::RenderWindow window( sf::VideoMode( { 1224, 1188 } ), "SFML works!" );
	window.setVerticalSyncEnabled(true);
	// sf::CircleShape shape( 100.f );
	// shape.setFillColor( sf::Color::Red);
	//---------------------------------
	sf::Texture texture;
	texture.loadFromFile("/home/maluvin/Gera/cmake-sfml-project/src/walk.png");

	sf::Sprite sprite(texture);

	sf::Clock clock;
	
	int frame = 0;
	int frame_vertical = 1;

	const int frameWidth = 1224;
	const int frameHeight = 1188;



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
					{frame * frameWidth, frame_vertical*frameHeight},
					{frameWidth, frameHeight}
				)
			);
			if(frame == 3){
				frame_vertical = (frame_vertical + 1) % 4;
			}

			clock.restart();
		}

		window.clear();
		window.draw(sprite);
		window.display();
	}
}
