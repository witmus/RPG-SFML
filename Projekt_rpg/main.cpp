#include "Header.h"
#include "GameEngine.h"

int main()
{
	sf::Music music;
	music.openFromFile("gm1.wav");
	music.play();
	music.setLooping(true);
	sf::RenderWindow window(sf::VideoMode(sf::Vector2u(1280, 960)), "D&S", sf::Style::Close | sf::Style::Titlebar);
	window.setKeyRepeatEnabled(false);
	DisplayStartScreen(&window);
	while (window.isOpen())
	{
		while (const std::optional event = window.pollEvent())
		{
			if (event->is<sf::Event::Closed>())
			{
				window.close();
				return 0;
			}
			else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
			{
				std::cout << "key pressed" << std::endl;
				if (keyPressed->scancode == sf::Keyboard::Scancode::Enter)
				{
					std::cout << "enter" << std::endl;
					window.clear();
					goto test;
				}
			}
		}
	}
test:
	int CharacterSelection = DisplayClassSelection(&window);
	Knight k(&window);
	Priestess p(&window);
	Barbarian b(&window);
	Witch w(&window);
	Character * hero;
	switch(CharacterSelection)
	{
		case 1:
			hero = &k;
			break;
		case 2:
			hero = &p;
			break;
		case 3:
			hero = &b;
			break;
		case 4:
			hero = &w;
			break;
		default:
			hero = nullptr;
	}
	hero->InitializeSkillset();
	GameEngine engine(&window, CharacterSelection, hero);
	engine.Run();
	music.setLooping(false);
	return 0;
}