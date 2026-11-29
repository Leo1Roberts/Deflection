#ifndef EMPTY_SCREEN_H
#define EMPTY_SCREEN_H

#include "Level.h"
#include "Screen.h"
#include "Ship.h"
#include "utilities/CameraPerspective.h"

class UIHorizontalList;


class GameScreen : public Screen {
public:
	GameScreen(int levelNumber, const std::function<void(int)>& enterLobbyCallback, const std::string& playerName);

	void processEvent(const Event& event) override;
	void update(microseconds dt) override;
	void render() override;

private:
	void doResize() override;

	void drawObject(const Mesh<ObjectVertex>* model, const Texture* texture, glm::vec3 position, const glm::mat3& rotation, glm::vec3 scale = glm::vec3(1.f)) const;

	void restart();

	std::function<void(int)> enterLobbyCallback;
	const std::string& playerName;

	std::unique_ptr<Level> level;
	CameraPerspective camera;
	Ship ship;

	float accumulator = 0.f;
	microseconds timer = 0;

	enum class Status { Active, Crashed, Completed };
	Status status = Status::Active;

	UIText* speed;
	UIText* fuel;
	UIText* time;
	UIText* levelName;
	UIPanel* levelCompleteDisplay;
	UIText* finalTimeText;
	UIText* messageText;
	UIHorizontalList* table;
	UIPanel* levelFailedDisplay;

	void fillTable(int levelNo, int pos);
};


#endif // EMPTY_SCREEN_H
