#include "LobbyScreen.h"

#include "Level.h"
#include "ui/Theme.h"
#include "ui/UIButton.h"
#include "ui/UIList.h"
#include "ui/UITextBox.h"


LobbyScreen::LobbyScreen(const std::function<void(int)>& playLevelCallback) {
	auto l = uiManager.addNode<UIVerticalList>(30.f, 0.f);
	l->setLayout({
		.anchor = Anchor::Centre,
		.widthMode  = SizingMode::Wrap,
		.heightMode = SizingMode::Wrap,
	});

	auto levelSelector = l->addChild<UIHorizontalList>(10.f, 0.f);
	levelSelector->setLayout({
		.anchor = Anchor::Centre,
		.widthMode  = SizingMode::Wrap,
		.heightMode = SizingMode::Wrap,
	});

	auto levelLabel = levelSelector->addChild<UIText>("Level", Theme::TitleText);
	levelLabel->setLayout({
		.anchor = Anchor::Centre,
		.widthMode  = SizingMode::Wrap,
		.heightMode = SizingMode::Wrap,
	});

	auto number = levelSelector->addChild<UITextBox>(TextInputBuffer::Positive2DigitInt, Theme::TitleTextBox);
	number->setLayout({
		.anchor = Anchor::Centre,
		.widthMode  = SizingMode::Absolute, .width = 50.f,
		.heightMode = SizingMode::Wrap,
		.padding = glm::vec2(6.f),
	});
	number->setInitialText("0");

	auto playButton = l->addChild<UIButton>("Play", Theme::BigButton);
	playButton->setOnTrigger([=] { playLevelCallback(number->getValue<int>()); });
	playButton->setLayout({
		.anchor = Anchor::Centre,
		.widthMode  = SizingMode::Wrap,
		.heightMode = SizingMode::Wrap,
		.padding = {60.f, 30.f}
	});
	playButton->setTextLayout({
		.anchor = Anchor::Centre,
		.widthMode  = SizingMode::Wrap,
		.heightMode = SizingMode::Wrap,
	});
}
