#include "GameMode.h"

GameMode::GameMode() {
	enterLobby();
}


void GameMode::tick(microseconds dt) {
	if (scheduledScreenChange) {
		scheduledScreenChange();
		scheduledScreenChange = nullptr;
	}

	if (activeScreen) {
		activeScreen->update(dt);
		activeScreen->render();
	}
}


void GameMode::enterLobby() {
	lobbyScreen = std::make_unique<LobbyScreen>(
		[this](int number) { scheduledScreenChange = [this, number] { playLevel(number); }; } );
	resizeToMatchActiveScreen(lobbyScreen.get());
	activeScreen = lobbyScreen.get();
}

void GameMode::playLevel(int number) {
	gameScreen = std::make_unique<GameScreen>(number,
		[this] { scheduledScreenChange = [this] { enterLobby(); }; });
	resizeToMatchActiveScreen(gameScreen.get());
	activeScreen = gameScreen.get();
}