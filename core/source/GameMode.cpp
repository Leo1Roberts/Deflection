#include "GameMode.h"

#include "ui/Theme.h"
#include "ui/UIButton.h"
#include "ui/UIDialogue.h"
#include "ui/UIList.h"
#include "ui/UITextBox.h"

GameMode::GameMode() : changePlayerDialogue(uiManager.addNode<UIDialogue>()) {
	auto closeDialogue = [this] {
		changePlayerDialogue->deactivate();
	};
	changePlayerDialogue->setOnReturn(closeDialogue);


	auto playerDisplay = uiManager.addNode<UIButton>("Player: " + playerName, Theme::SecondaryButton);
	playerDisplay->setLayout({
		.anchor = Anchor::BottomCentre,
		.widthMode  = SizingMode::Wrap,
		.heightMode = SizingMode::Wrap,
		.padding = glm::vec2(10.f),
		.margin = glm::vec2(15.f),
	});
	playerDisplay->setTextLayout({
		.widthMode  = SizingMode::Wrap,
		.heightMode = SizingMode::Wrap,
	});


	changePlayerDialogue->setLayout({
		.widthMode  = SizingMode::Absolute, .width = 300.f,
		.heightMode = SizingMode::Wrap,
		.padding = glm::vec2(20.f)
	});

	auto content = changePlayerDialogue->addChild<UIVerticalList>(20.f, 0.f);
	content->setLayout({
		.anchor = Anchor::Centre,
		.widthMode  = SizingMode::Stretch,
		.heightMode = SizingMode::Wrap,
	});

	auto title = content->addChild<UIText>("Player name", Theme::TitleText);
	title->setLayout({ .heightMode = SizingMode::Wrap });

	auto textBox = content->addChild<UITextBox>(TextInputBuffer::PlayerName, Theme::PrimaryTextBox);
	textBox->setLayout({
		.widthMode  = SizingMode::Stretch,
		.heightMode = SizingMode::Wrap,
		.padding = glm::vec2(10.f)
	});
	textBox->setInitialText(playerName);

	auto confirm = [this, textBox, playerDisplay] {
		auto name = textBox->getValue<const std::string&>();
		if (!name.empty()) {
			playerName = name;
			changePlayerDialogue->deactivate();
			playerDisplay->setText("Player: " + playerName);
		}
	};

	changePlayerDialogue->setOnConfirm(confirm);

	changePlayerDialogue->deactivate();

	auto buttonsRow = content->addChild<UIHorizontalList>(0.f, 0.f);
	buttonsRow->setLayout({
		.widthMode  = SizingMode::Stretch,
		.heightMode = SizingMode::Wrap,
	});

	auto cancel = buttonsRow->addChild<UIButton>("Cancel", Theme::SecondaryButton);
	cancel->setLayout({
		.widthMode  = SizingMode::Wrap,
		.heightMode = SizingMode::Wrap,
		.padding = glm::vec2(10.f)
	});
	cancel->setTextLayout({
		.widthMode  = SizingMode::Wrap,
		.heightMode = SizingMode::Wrap,
	});
	cancel->setOnTrigger(closeDialogue);

	buttonsRow->addChild<UIContainer>(); // Spacer

	auto confirmButton = buttonsRow->addChild<UIButton>("Confirm", Theme::PrimaryButton);
	confirmButton->setLayout({
		.widthMode  = SizingMode::Wrap,
		.heightMode = SizingMode::Wrap,
		.padding = glm::vec2(10.f)
	});
	confirmButton->setTextLayout({
		.widthMode  = SizingMode::Wrap,
		.heightMode = SizingMode::Wrap,
	});
	confirmButton->setOnTrigger(confirm);


	auto openDialogue = [this, textBox] {
		changePlayerDialogue->activate();
		uiManager.changeFocus(textBox, true);
	};
	playerDisplay->setOnTrigger(openDialogue);

	openDialogue();


	lobbyScreen = std::make_unique<LobbyScreen>(
		[this](int number) { scheduledScreenChange = [this, number] { playLevel(number); }; } );
	enterLobby(0);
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

	uiManager.update(dt);
	uiManager.render();
}


void GameMode::resize(int windowWidth, int windowHeight, float windowDPI) {
	uiManager.resize(windowWidth, windowHeight, windowDPI);
	AppMode::resize(windowWidth, windowHeight, windowDPI);
}


void GameMode::processEvent(const Event& event) {
	if (!uiManager.processEvent(event) && !changePlayerDialogue->isActive())
		activeScreen->processEvent(event);
}


std::optional<Cursor> GameMode::queryCursor() const {
	if (auto c = uiManager.queryCursor())
		return c;
	return AppMode::queryCursor();
}


void GameMode::enterLobby(int number) {
	resizeToMatchActiveScreen(lobbyScreen.get());
	activeScreen = lobbyScreen.get();
	lobbyScreen->fillLevel(number);
}

void GameMode::playLevel(int number) {
	gameScreen = std::make_unique<GameScreen>(number,
		[this](int num) { scheduledScreenChange = [this, num] { enterLobby(num); }; }, playerName);
	resizeToMatchActiveScreen(gameScreen.get());
	activeScreen = gameScreen.get();
}