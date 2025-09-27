#pragma once
#include <SFML/Audio.hpp>
class Music
{
private:
	sf::Music menuMusic[3]; // CHECK: debe seguir el estandar de nombres para variables plurales
	sf::Music inGameMusic[3]; // CHECK: debe seguir el estandar de nombres para variables plurales
	sf::Music sfx[5];
public:
	Music();
	~Music();
	void stopAllMenuMusic();
	void playMenuSound(int index);
	void stopMenuSound(int index);
	void playInGameSound(int index);
	void stopInGameSound(int index);
	sf::Music& getMenuMusic(int index);
	void playRandomMenuMusic(int currentMenuMusic);
	void stopAllMusic();
	sf::Music& getInGameMusic(int index);
	void playRandomInGameMusic(int currentInGameMusic);
	void playSFX(int index);
	void stopAllInGameMusic();
};

