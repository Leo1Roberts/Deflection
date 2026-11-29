#ifndef EMPTY_MODE_H
#define EMPTY_MODE_H

#include "AppMode.h"
#include "GameScreen.h"
#include "LobbyScreen.h"

class UIDialogue;


class GameMode : public AppMode {
public:
	GameMode();

	void tick(microseconds dt) override;
	void resize(int windowWidth, int windowHeight, float windowDPI) override;
	void processEvent(const Event& event) override;
	[[nodiscard]] std::optional<Cursor> queryCursor() const override;

private:
	void enterLobby(int number);
	void playLevel(int number);

	std::function<void()> scheduledScreenChange;

	std::unique_ptr<LobbyScreen> lobbyScreen;
	std::unique_ptr<GameScreen> gameScreen;

	std::string playerName{"default"};

	UIManager uiManager;
	UIDialogue* changePlayerDialogue;
};


#endif // EMPTY_MODE_H
