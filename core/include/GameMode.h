#ifndef EMPTY_MODE_H
#define EMPTY_MODE_H

#include "AppMode.h"
#include "GameScreen.h"
#include "LobbyScreen.h"


class GameMode : public AppMode {
public:
	GameMode();

	void tick(microseconds dt) override;

private:
	void enterLobby();
	void playLevel(int number);

	std::function<void()> scheduledScreenChange;

	std::unique_ptr<LobbyScreen> lobbyScreen;
	std::unique_ptr<GameScreen> gameScreen;
};


#endif // EMPTY_MODE_H
