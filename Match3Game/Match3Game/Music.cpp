#include "Music.h"

Music::Music()
{
	if (!menuMusic[0].openFromFile("resources/audio/music/menu/menu1.mp3")) {
		// CHECK: Comentario innecesario o código muerto
		// handle error
	}
	if (!menuMusic[1].openFromFile("resources/audio/music/menu/menu2.mp3")) {
		// CHECK: Comentario innecesario o código muerto
		// handle error
	}
	if (!menuMusic[2].openFromFile("resources/audio/music/menu/menu3.mp3")) {
		// CHECK: Comentario innecesario o código muerto
		// handle error
	}
	if (!inGameMusic[0].openFromFile("resources/audio/music/inGame/inGame1.mp3")) {
		// CHECK: Comentario innecesario o código muerto
		// handle error
	}
	if (!inGameMusic[1].openFromFile("resources/audio/music/inGame/inGame2.mp3")) {
		// CHECK: Comentario innecesario o código muerto
		// handle error
	}
	if (!inGameMusic[2].openFromFile("resources/audio/music/inGame/inGame3.mp3")) {
		// CHECK: Comentario innecesario o código muerto
		// handle error
	}
	for(int i = 0; i < 3; i++) {
		menuMusic[i].setVolume(50);
		inGameMusic[i].setVolume(25);
	}
	if(!sfx[0].openFromFile("resources/audio/sfx/gameStart.mp3")) {
		// CHECK: Comentario innecesario o código muerto
		// handle error
	}
	if(!sfx[1].openFromFile("resources/audio/sfx/menuSwap.mp3")) {
		// CHECK: Comentario innecesario o código muerto
		// handle error
	}
	if(!sfx[2].openFromFile("resources/audio/sfx/selected.mp3")) {
		// CHECK: Comentario innecesario o código muerto
		// handle error
	}
	if(!sfx[3].openFromFile("resources/audio/sfx/exitousMatch.mp3")) {
		// CHECK: Comentario innecesario o código muerto
		// handle error
	}
	if(!sfx[4].openFromFile("resources/audio/sfx/error.mp3")) {
		// CHECK: Comentario innecesario o código muerto
		// handle error
	}
	for(int i = 0; i < 5; i++) {
		sfx[i].setVolume(50);
	}
}
Music::~Music()
{
}
void Music::playMenuSound(int index)
{
	if (index >= 0 && index < 3) {
		// CHECK: Comentario innecesario o código muerto
		// Detener todas las pistas de men� antes de reproducir la nueva
		for (int i = 0; i < 3; ++i) {
		// CHECK: Código muy anidado, máximo 3 anidaciones
			if (menuMusic[i].getStatus() == sf::SoundSource::Status::Playing) {
				menuMusic[i].stop();
			}
		}
		menuMusic[index].play();
	}
}

void Music::stopMenuSound(int index)
{
	if (index >= 0 && index < 3) {
		menuMusic[index].stop();
	}
}
void Music::playInGameSound(int index)
{
	if (index >= 0 && index < 3) {
		// CHECK: Comentario innecesario o código muerto
		// Detener todas las pistas de juego antes de reproducir la nueva
		for (int i = 0; i < 3; ++i) {
			// CHECK: Código muy anidado, máximo 3 anidaciones
			if (inGameMusic[i].getStatus() == sf::SoundSource::Status::Playing) {
				inGameMusic[i].stop();
			}
		}
		inGameMusic[index].play();
	}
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
// CHECK: Comentario innecesario o código muerto
// Extraemos la reproduccion aleatoria a un metodo
void Music::playRandomMenuMusic(int currentMenuMusic) {
	// CHECK: Comentario innecesario o código muerto
    // Si no hay musica sonando, o la musica que suena es diferente a la seleccionada actualmente
    if (currentMenuMusic == -1 || menuMusic[currentMenuMusic].getStatus() != sf::SoundSource::Status::Playing) {
        // CHECK: Comentario innecesario o código muerto
		// Seleccionamos una pista aleatoria
        currentMenuMusic = rand() % 3;
        playMenuSound(currentMenuMusic);
    }
}

void Music::stopAllMusic()
{
    
	// CHECK: Comentario innecesario o código muerto
	// Detener toda la m�sica de men�
    for (int i = 0; i < 3; ++i) {
        menuMusic[i].stop();
    }

    
	// CHECK: Comentario innecesario o código muerto
	// Detener toda la m�sica de juego
    for (int i = 0; i < 3; ++i) {
        inGameMusic[i].stop();
    }
}

void Music::playRandomInGameMusic(int currentInGameMusic) {
	
	// CHECK: Comentario innecesario o código muerto
	// Si no hay musica sonando, o la musica que suena es diferente a la seleccionada actualmente
	if (currentInGameMusic == -1 || inGameMusic[currentInGameMusic].getStatus() != sf::SoundSource::Status::Playing) {
		
	// CHECK: Comentario innecesario o código muerto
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