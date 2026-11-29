#ifndef LOBBY_SCREEN_H
#define LOBBY_SCREEN_H

#include "Screen.h"

class UIHorizontalList;
class UITextBox;


class LobbyScreen : public Screen {
public:
	explicit LobbyScreen(const std::function<void(int)>& playLevelCallback);

	void fillLevel(int level);

private:
	void fillTable(int level);
	UITextBox* number;
	UIHorizontalList* table;
};


#endif // LOBBY_SCREEN_H
