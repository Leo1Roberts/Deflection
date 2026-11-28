#ifndef LOBBY_SCREEN_H
#define LOBBY_SCREEN_H

#include "Screen.h"


class LobbyScreen : public Screen {
public:
	explicit LobbyScreen(const std::function<void(int)>& playLevelCallback);
};


#endif // LOBBY_SCREEN_H
