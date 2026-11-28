#include "LobbyScreen.h"

#include <iostream>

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
		.widthMode  = SizingMode::Wrap,
		.heightMode = SizingMode::Wrap,
	});

	auto levelLabel = levelSelector->addChild<UIText>("Choose Level:", TextStyle{
		.color = Color::White
	});
	levelLabel->setLayout({
		.anchor = Anchor::Centre,
		.widthMode  = SizingMode::Wrap,
		.heightMode = SizingMode::Wrap,
	});

	auto number = levelSelector->addChild<UITextBox>(TextInputBuffer::Positive2DigitInt, Theme::PrimaryTextBox);
	number->setLayout({
		.anchor = Anchor::Centre,
		.widthMode  = SizingMode::Absolute, .width = 50.f,
		.heightMode = SizingMode::Wrap,
		.padding = glm::vec2(6.f),
	});
	number->setInitialText("1");

	auto playButton = l->addChild<UIButton>("Play", Theme::SuccessButton);
	playButton->setOnTrigger([=] { playLevelCallback(number->getValue<int>()); });
	playButton->setLayout({
		.anchor = Anchor::Centre,
		.widthMode  = SizingMode::Wrap,
		.heightMode = SizingMode::Wrap,
		.padding = {20.f, 15.f}
	});
	playButton->setTextLayout({
		.anchor = Anchor::Centre,
		.widthMode  = SizingMode::Wrap,
		.heightMode = SizingMode::Wrap,
	});
}
