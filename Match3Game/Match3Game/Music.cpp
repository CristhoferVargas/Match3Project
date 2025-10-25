#include "Music.h"

Music::Music()
{// NOTE: Complete this code it is important deal with errors
	if (!menuMusic[0].openFromFile("resources/audio/music/menu/menu1.mp3")) {
	}
	// NOTE: Complete this code it is important deal with errors
	if (!menuMusic[1].openFromFile("resources/audio/music/menu/menu2.mp3")) {
	}
	// NOTE: Complete this code it is important deal with errors
	if (!menuMusic[2].openFromFile("resources/audio/music/menu/menu3.mp3")) {	
	}
	// NOTE: Complete this code it is important deal with errors
	if (!inGameMusic[0].openFromFile("resources/audio/music/inGame/inGame1.mp3")) {	
	}
	// NOTE: Complete this code it is important deal with errors
	if (!inGameMusic[1].openFromFile("resources/audio/music/inGame/inGame2.mp3")) {
	}
	// NOTE: Complete this code it is important deal with errors
	if (!inGameMusic[2].openFromFile("resources/audio/music/inGame/inGame3.mp3")) {
	}
	for(int i = 0; i < 3; i++) {
		menuMusic[i].setVolume(50);
		inGameMusic[i].setVolume(25);
	}
	// NOTE: Complete this code it is important deal with errors
	if(!sfx[0].openFromFile("resources/audio/sfx/gameStart.mp3")) {
	}
	// NOTE: Complete this code it is important deal with errors
	if(!sfx[1].openFromFile("resources/audio/sfx/menuSwap.mp3")) {
	}
	// NOTE: Complete this code it is important deal with errors
	if(!sfx[2].openFromFile("resources/audio/sfx/selected.mp3")) {
	}
	// NOTE: Complete this code it is important deal with errors
	if(!sfx[3].openFromFile("resources/audio/sfx/exitousMatch.mp3")) {
	}
	// NOTE: Complete this code it is important deal with errors
	if(!sfx[4].openFromFile("resources/audio/sfx/error.mp3")) {
	}
	for(int i = 0; i < 5; i++) {
		sfx[i].setVolume(50);
	}
}
Music::~Music()
{
}
void Music::stopAllMenuMusic() {
    for (int i = 0; i < 3; ++i) {
        if (menuMusic[i].getStatus() == sf::SoundSource::Status::Playing) {
            menuMusic[i].stop();
        }
    }
}

void Music::playMenuSound(int index)
{
	// NOTE: Always use brackets in for or if statements block
    if (index < 0 || index >= 3)
        return;

    stopAllMenuMusic();
    menuMusic[index].play();
}

void Music::stopMenuSound(int index)
{
	if (index >= 0 && index < 3) {
		menuMusic[index].stop();
	}
}
void Music::playInGameSound(int index)
{
    if (index < 0 || index >= 3)
        return;

    stopAllInGameMusic();
    inGameMusic[index].play();
}

void Music::stopInGameSound(int index)
{
	if (index >= 0 && index < 3) {
		inGameMusic[index].stop();
	}
}

sf::Music& Music::getMenuMusic(int index)
{
    return menuMusic[index];
}

sf::Music& Music::getInGameMusic(int index)
{
    return inGameMusic[index];
}

// Extraemos la reproduccion aleatoria a un metodo
void Music::playRandomMenuMusic(int currentMenuMusic) {
	
    // Si no hay musica sonando, o la musica que suena es diferente a la seleccionada actualmente
    if (currentMenuMusic == -1 || menuMusic[currentMenuMusic].getStatus() != sf::SoundSource::Status::Playing) {
        
		// Seleccionamos una pista aleatoria
        currentMenuMusic = rand() % 3;
        playMenuSound(currentMenuMusic);
    }
}

void Music::stopAllMusic()
{
    
	// NOTE: comentario innecesario
	// Detener toda la m�sica de men�
    for (int i = 0; i < 3; ++i) {
		menuMusic[i].stop();
    }
	
    
	
	// NOTE: comentario innecesario
	// Detener toda la m�sica de juego
    for (int i = 0; i < 3; ++i) {
		inGameMusic[i].stop();
    }
}

void Music::playRandomInGameMusic(int currentInGameMusic) {
	// NOTE: comentario innecesario
	// Si no hay musica sonando, o la musica que suena es diferente a la seleccionada actualmente
	if (currentInGameMusic == -1 || inGameMusic[currentInGameMusic].getStatus() != sf::SoundSource::Status::Playing) {
		
		// NOTE: comentario innecesario
		// Seleccionamos una pista aleatoria
		currentInGameMusic = rand() % 3;
		playInGameSound(currentInGameMusic);
	}
}

void Music::playSFX(int index)
{
    if (index >= 0 && index < 5) {
        sfx[index].play();
       }
   }

void Music::stopAllInGameMusic() {
    for (int i = 0; i < 3; ++i) {
        if (inGameMusic[i].getStatus() == sf::SoundSource::Status::Playing) {
            inGameMusic[i].stop();
        }
    }
}