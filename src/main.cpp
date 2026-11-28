#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <algorithm>
#include <random>
#include <sstream>
#include <vector>
#include <iostream>
#include <string>
#include "Player.hpp"
#include <windows.h>
using namespace std;

#define path "C:/Users/malyu/OneDrive/Рабочий стол/To_Del/t_rex/sfml_homework/src/"

enum class PlayerState {
	Standing, // Стоит
	Jumping,  // В прыжке
	Sitting   // Присел
};



class Player {
public:
	Player(float groundYy, std::string pathtotexture,  sf::Vector2f scale ={1.0,1.0}) :
		groundY(groundYy),  texture(loadTexture(pathtotexture)),sprite(texture), sound_jump(buffer_jump1), frame_x(0), frame_y(0), MyboundingBox({}) {
		if (!texture.loadFromFile(pathtotexture)) {
			std::cerr << "Ошибка загрузки текстуры!\n";
		}

		// if (!buffer_jump1.loadFromFile(path"sound1.mp3")) {
		// 	std::cerr << "Ошибка загрузки звука!\n";
		// 	cout<<"***------------------------***"<<'\n';
		// }
		// sprite.setTexture(texture);

		sprite.setScale(scale);
		MyboundingBox = sprite.getGlobalBounds();
		cout<<"Player x: "<<MyboundingBox.size.x<<endl;
		cout<<"Player y: "<<MyboundingBox.size.y<<endl;
		frame_x = 5;
		frame_y = 1;
		const sf::Vector2u textureSize = texture.getSize();
		frameheight = textureSize.y/frame_y;
		framewidth = textureSize.x/frame_x;

		    reset();
		frame_x = 0;
		frame_y = 0;
		}

	void jump() {
		if (state == PlayerState::Standing){
			velocityY = JumpSpeed;
			state = PlayerState::Jumping;
			sound_jump.play();
		}
	}

	void sit() {
		if (state == PlayerState::Standing) {
            state = PlayerState::Sitting;
        }
	}
	void update(float dt) {
		if (state == PlayerState::Jumping) {
			velocityY += Gravity * dt;
			// cout<<Gravity * dt<<endl;
			// cout<<velocityY<<endl;
			// cout<<velocityY*dt<<endl;
			position.y += velocityY * dt;
			// Приземление
			if (position.y >= groundY) {
				position.y = groundY;
				velocityY = 0.f;
				state = PlayerState::Standing;
			}


		}
			animationTime_ += dt;
	}

	
	void draw(sf::RenderTarget& target)  {
		const sf::Color color_green(0, 255, 0);
		const sf::Color color_red(255, 0, 0);
		const sf::Color color_blue(0, 0, 255);

		//sf::RectangleShape body({200.f, 200.f});
		//body.setPosition({position.x, position.y - 30.f});
		sprite.setPosition({position.x, position.y - 30.f});

		bool downPressed = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S);

		if (state == PlayerState::Sitting && !downPressed) {
			state = PlayerState::Standing; // Встаем только когда кнопка отпущена
		}
		//sitting
		switch (state) {
			case PlayerState::Jumping:
				sprite.setPosition({position.x, position.y});
				break;
			case PlayerState::Standing:
				sprite.setPosition({position.x, position.y});

					if (animationTime_ >= AnimationPeriod) {
						animationTime_ = 0.f;
						frame_x++;
						// if (frame_x > 3) {
						// 	frame_y = (frame_y + 1)%4;
						// }
						frame_x %=3;

					}

					//frame =  2 + frame%2;
					sprite.setTextureRect(
						sf::IntRect(
							{frame_x * framewidth, frame_y * frameheight},
							{framewidth, frameheight}
						)
					);
				break;
			case PlayerState::Sitting:
				sprite.setPosition({position.x, position.y});
				if (animationTime_ >= AnimationPeriod) {
					animationTime_ = 0.f;
					frame_x = 3 + (frame_x - 3 + 1) % 2;
				}
				//frame =  2 + frame%2;
				sprite.setTextureRect(
					sf::IntRect(
						{frame_x * framewidth, frame_y * frameheight},
						{framewidth, frameheight}
					)
				);
				break;
		}
		target.draw(sprite);
	}
	bool contains(sf::FloatRect &EnemyboundingBox) const {

		if (const std::optional intersection = MyboundingBox.findIntersection(EnemyboundingBox))
		{
			cout<<"COLLISION DETECTED"<<endl;
			return true;
		}
		return false;
	}
	static sf::Texture loadTexture(const std::string& filePath)
	{
		sf::Texture texture;

		if (!texture.loadFromFile(filePath))
			throw std::runtime_error("Failed to load texture");

		return texture;
	}
	void reset() {
		    position = {90.f, groundY};
		    velocityY = 0.f;
		state = PlayerState::Standing;
		}

private:
	float groundY;
	sf::Vector2f position;
	float velocityY = 0.f;
	int framewidth;
	int frameheight;
	int frame_x;
	int frame_y;
	PlayerState state = PlayerState::Standing;
	static constexpr float Gravity = 1850.f;
	static constexpr float JumpSpeed = -900.f;
	// sf::Texture texture{path"T-Rex.png"};
	sf::Texture texture;
	sf::Sprite sprite;
	sf::SoundBuffer buffer_jump1;
	sf::Sound sound_jump;
	float animationTime_ = 0.f;
	float AnimationPeriod = 0.16f;
	sf::FloatRect MyboundingBox;
};

enum class EnemyType {
	SmallCactus1,
	SmallCactus2,
	SmallCactus3,
	BigCactus1,
	BigCactus2,
	BigCactus3,
	Pterodactyl,
	Ground
};

class Enemy {
public:
    // groundY — координата земли (нижняя граница препятствия), spawnX — точка появления справа.
    Enemy(float groundYy, float groundXx, const std::string pathToTexture, EnemyType enemyType)
        : type_(enemyType), groundY_(groundYy), spawnX_(groundXx),  texture_(loadTexture(pathToTexture)),sprite_(texture_),MyboundingBox({})  {
     //    if (!texture_.loadFromFile(pathToTexture)) {
     //        throw std::runtime_error("Ошибка загрузки текстуры: " + pathToTexture);
     //    }
    	// sprite_.setTexture(texture_);
    	MyboundingBox = sprite_.getGlobalBounds();
    	cout<<"Pterodact x: "<<MyboundingBox.size.x<<endl;
    	cout<<"Pterodact y: "<<MyboundingBox.size.y<<endl;
        const sf::Vector2u textureSize = texture_.getSize();

        framesCount = (type_ == EnemyType::Pterodactyl) ? 4 : 1;

        frameSize_ = {textureSize.x / framesCount, textureSize.y};
        reset();
    }
	static sf::Texture loadTexture(const std::string& filePath)
    {
    	sf::Texture texture;

    	if (!texture.loadFromFile(filePath))
    		throw std::runtime_error("Failed to load texture");

    	return texture;
    }
    void update(float dt, float speed) {
        position_.x -= speed * dt;

        // Кадры меняются ТОЛЬКО у птеродактиля.
        if (isAnimated()) {
            animationTime_ += dt;
            if (animationTime_ >= AnimationPeriod) {
                animationTime_ = 0.f;
                setFrame((currentFrame_ + 1) % framesCount);
            }
        }
    	if (position_.x<= 0) {
    		//костыль с координатой спавна. В конструктор передается начальная координата а спавниться должен от края.
    		//решение: сдвигать на 1000 пикселей что бы хватило установить точку спавна за пределами края
    		position_.x = spawnX_ + 1000;
    		if (type_ == EnemyType::Pterodactyl) {
    			int shift_y = rand()%200;
    			position_.y = groundY_ - shift_y;
    		}else if (type_ == EnemyType::SmallCactus1) {
    			position_.y = (rand()%2 == 0) ? groundY_ + 20:groundY_ - 20;
    		}
    	}
        sprite_.setPosition(position_);
    }

    void draw(sf::RenderTarget& target) const {
        target.draw(sprite_);
    }

    // sf::FloatRect bounds() const {
    //     constexpr float padding = 4.f;
    //     return {position_.x + padding, position_.y + padding, (float)(frameSize_.x) - 2.f * padding, (float)(frameSize_.y) - 2.f * padding};
    // }

    bool isOffscreen() const {
        return position_.x + static_cast<float>(frameSize_.x) < 0.f;
    }

    void reset() {
        // groundY — линия земли; нижняя граница текстуры ставится на неё.
        position_ = {spawnX_, groundY_ };//- static_cast<float>(frameSize_.y)
        currentFrame_ = 0;
        animationTime_ = 0.f;
        setFrame(0);
    }

    bool isAnimated() const { return type_ == EnemyType::Pterodactyl; }

	sf::FloatRect& getbounds() {
	    return MyboundingBox;
    }

private:
    void setFrame(unsigned frame) {
        currentFrame_ = frame;
    	int xOffset = frame * frameSize_.x;
    	int a = frameSize_.x;
    	int b = frameSize_.y;
        sprite_.setTextureRect(sf::IntRect(
            {xOffset, 0},
            {a, b}
            ));
        sprite_.setPosition(position_);
    }

    EnemyType type_;
    float groundY_;
    float spawnX_;
    sf::Vector2f position_;
    sf::Texture texture_;
    sf::Sprite sprite_;
    sf::Vector2u frameSize_{};
    unsigned currentFrame_ = 0;
    float animationTime_ = 0.f;
	int framesCount;
    float AnimationPeriod = 0.16f;
	sf::FloatRect MyboundingBox;
};

// namespace {
// 	constexpr unsigned Width = 1000, Height = 420;
// 	constexpr float GroundY = 345.f;
//
// 	bool jumpPressed(const sf::Event& event) {
// 		return (event.type == sf::Event::KeyPressed && (event.key.code == sf::Keyboard::Space || event.key.code == sf::Keyboard::Up))|| event.type == sf::Event::MouseButtonPressed;
// 	}
// }
//в данном класе не реализовано движение двух спрайтов независимо друг к другу последовательно для создания ээфекта непрырывной земли
class Path {
public:
    // groundY — координата земли (нижняя граница препятствия), spawnX — точка появления справа.
    Path(float groundYy, float groundXx, const std::string pathToTexture, EnemyType enemyType)
        : type_(enemyType), groundY_(groundYy), spawnX_(groundXx), sprite_(texture_), sprite2_(texture_)  {
        if (!texture_.loadFromFile(pathToTexture)) {
            throw std::runtime_error("Ошибка загрузки текстуры: " + pathToTexture);
        }
    	sprite_.setTexture(texture_);
    	sprite2_.setTexture(texture_);

    	textureSize = texture_.getSize();

        //framesCount = (type_ == EnemyType::Ground) ? 3 : 1;
        framesCount = 1;

        //frameSize_ = {textureSize.x / framesCount, textureSize.y};
        frameSize_ = {textureSize.x, textureSize.y};
        reset();
    }

    void update(float dt, float speed) {
        position_.x -= speed * dt;
        position2_.x -= speed * dt;
    	if ((position_.x+frameSize_.x)<= 0) {
    		position_.x = position2_.x + frameSize_.x;
    		sprite_.setPosition(position_);
    	}
    	if ((position2_.x+frameSize_.x)<= 0) {
    		position2_.x =  position_.x + frameSize_.x;
    		sprite2_.setPosition(position2_);
    	}
        sprite_.setPosition(position_);
        sprite2_.setPosition(position2_);
    }

    void draw(sf::RenderTarget& target) const {
        target.draw(sprite_);
    	target.draw(sprite2_);
    }

    // sf::FloatRect bounds() const {
    //     constexpr float padding = 4.f;
    //     return {position_.x + padding, position_.y + padding, (float)(frameSize_.x) - 2.f * padding, (float)(frameSize_.y) - 2.f * padding};
    // }

    // bool isOffscreen() const {
    //     return position_.x + static_cast<float>(frameSize_.x) < 0.f;
    // }

    void reset() {
        // groundY — линия земли; нижняя граница текстуры ставится на неё.
        position_ = {0, groundY_ };//- static_cast<float>(frameSize_.y)
        position2_ = {position_.x + static_cast<float>(textureSize.x), groundY_ };
        currentFrame_ = 0;
        animationTime_ = 0.f;
        //setFrame(0);
    	sprite_.setTextureRect(sf::IntRect(
			{0, 0},
			{static_cast<signed int>(frameSize_.x), static_cast<signed int>(frameSize_.y)}
			));
    	sprite2_.setTextureRect(sf::IntRect(
			{0, 0},
			{static_cast<signed int>(frameSize_.x), static_cast<signed int>(frameSize_.y)}
			));
    	sprite_.setPosition(position_);
    	sprite2_.setPosition(position2_);

    }

    //bool isAnimated() const { return type_ == EnemyType::Pterodactyl; }

private:
    // void setFrame(unsigned frame) {
    //     currentFrame_ = frame;
    // 	int xOffset = frame * frameSize_.x;
    // 	int a = frameSize_.x;
    // 	int b = frameSize_.y;
    //     sprite_.setTextureRect(sf::IntRect(
    //         {xOffset, 0},
    //         {a, b}
    //         ));
    //     sprite_.setPosition(position_);
    // }

    EnemyType type_;
    float groundY_;
    float spawnX_;
    sf::Vector2f position_;
    sf::Vector2f position2_;
    sf::Texture texture_;
    sf::Sprite sprite_;
    sf::Sprite sprite2_;
    sf::Vector2u frameSize_{};
	sf::Vector2u textureSize;
    unsigned currentFrame_ = 0;
    float animationTime_ = 0.f;
	int framesCount;
    float AnimationPeriod = 0.16f;
};

class TextureManager
{
public:
	bool load(const std::string& name,const std::string& filename)
	{
		sf::Texture texture;

		if (!texture.loadFromFile(filename))
			return false;

		textures[name] = std::move(texture);
		return true;
	}

	sf::Texture& get(const std::string& name)
	{
		return textures.at(name);
	}

private:
	std::unordered_map<std::string, sf::Texture> textures;
};



int main()
{
	sf::VideoMode desktopMode = sf::VideoMode::getDesktopMode();
	double screen_proportion = 0.8;
	float GroundY = (float)desktopMode.size.y*screen_proportion*0.7;//(float)desktopMode.size.y * 0.7;
	float GroundX = (float)desktopMode.size.x*screen_proportion*0.7;


	sf::RenderWindow window( sf::VideoMode( { static_cast<unsigned>(desktopMode.size.x*screen_proportion), static_cast<unsigned>(desktopMode.size.y*screen_proportion) } ), "T-Rex Runner" );
	// window.setVerticalSyncEnabled(true);
	Player player(GroundY, path"t_rex.png");
	Enemy ptero(GroundY,GroundX, path"ptera.png",EnemyType::Pterodactyl);
	Enemy cactus_1(GroundY,GroundX, path"Cactus01.png",EnemyType::SmallCactus1);
	Enemy cloud_1(100,GroundX, path"cloud.png",EnemyType::SmallCactus1);
	Enemy cloud_2(400,GroundX, path"cloud.png",EnemyType::SmallCactus1);
	Path gr_1(GroundY + 50.0,static_cast<unsigned>(desktopMode.size.x*screen_proportion), path"road1.png",EnemyType::Ground);


	sf::RectangleShape hitbox;

	hitbox.setPosition({500.0,500.0});
	hitbox.setSize({100.0,100.0});

	hitbox.setFillColor(sf::Color::Transparent);
	hitbox.setOutlineColor(sf::Color::Red);
	hitbox.setOutlineThickness(2.f);



	sf::Music music_back(path"hanging_tree.wav");
	music_back.setLooping(true);
	music_back.setVolume(100.f);
	sf::Clock clock;
	sf::Clock clock_2;
	//---------------------------------
	music_back.play();
	//sf::View camera(sf::FloatRect({camera_origin_X, camera_origin_Y},{ camera_size_X, camera_size_Y}));

	while ( window.isOpen() )
	{
		//window.setView(camera);

		//camera.move({0.5, 0.f});
		// camera.zoom(0.5f);
		float dt = std::min(clock.restart().asSeconds(), .05f);
		while ( const std::optional event = window.pollEvent() )
		{
			if ( event->is<sf::Event::Closed>() ) {
				window.close();
			}
			if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
				if (keyPressed->code == sf::Keyboard::Key::Space) {
					player.jump();
					}
			}
			if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
				if (keyPressed->code == sf::Keyboard::Key::S) {
					player.sit();
				}
			}
		}
		player.contains(cactus_1.getbounds());

		player.update(dt);
		ptero.update(dt, 400);
		cactus_1.update(dt, 300);
		cloud_1.update(dt, 200);
		cloud_2.update(dt, 250);
		gr_1.update(dt, 200);

		window.clear(sf::Color::White);

		window.draw(hitbox);
		ptero.draw(window);
		cactus_1.draw(window);
		cloud_1.draw(window);
		cloud_2.draw(window);
		player.draw(window);
		gr_1.draw(window);

		window.display();
	}
}
