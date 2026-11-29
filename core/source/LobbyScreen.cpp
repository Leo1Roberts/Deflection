#include "LobbyScreen.h"

#include "HighScores.h"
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

	number = levelSelector->addChild<UITextBox>(TextInputBuffer::Positive2DigitInt, Theme::TitleTextBox);
	number->setLayout({
		.anchor = Anchor::Centre,
		.widthMode  = SizingMode::Absolute, .width = 50.f,
		.heightMode = SizingMode::Wrap,
		.padding = glm::vec2(6.f),
	});
	number->setInitialText("0");
	number->setOnTextChange([this](const UITextBox& tb) {
		if (!tb.isEmpty())
			fillTable(tb.getValue<int>());
	});


	auto tableBox = l->addChild<UIPanel>(Theme::PrimaryPanel);
	tableBox->setLayout({
		.anchor = Anchor::Centre,
		.widthMode  = SizingMode::Wrap,
		.heightMode = SizingMode::Absolute, .height = 200.f,
		.padding = glm::vec2(6.f),
	});

	table = tableBox->addChild<UIHorizontalList>(5.f, 0.f);
	table->setLayout({
		.widthMode = SizingMode::Wrap,
		.padding = {2.f, 0.f}
	});

	fillTable(0);


	auto playButton = l->addChild<UIButton>("Play", Theme::BigButton);
	playButton->setOnTrigger([this, playLevelCallback] {
		if (!number->isEmpty())
			playLevelCallback(number->getValue<int>());
	});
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


void LobbyScreen::fillLevel(int level) {
	number->setText(std::to_string(level));
	fillTable(level);
}


void LobbyScreen::fillTable(int level) {
	uiManager.removeAllChildrenOfNode(table);

	auto posCol = table->addChild<UIVerticalList>(0.f, 0.f);
	posCol->setLayout({.widthMode = SizingMode::Absolute, .width = 24.f});
	posCol->addChild<UIText>("#", Theme::PrimaryTextCentred)->setLayout({.padding = glm::vec2(5.f)});

	for (int i = 0; i < 5; i++)
		posCol->addChild<UIText>(std::to_string(i + 1), Theme::StatsTextCentred)->setLayout({.padding = glm::vec2(5.f)});

	auto playerCol = table->addChild<UIVerticalList>(0.f, 0.f);
	playerCol->setLayout({.widthMode = SizingMode::Absolute, .width = 250.f});
	playerCol->addChild<UIText>("Player", Theme::PrimaryText)->setLayout({.padding = glm::vec2(5.f)});

	for (int i = 0; i < 5; i++) {
		std::string playerName = (HighScores::scores[level].size() > i) ? HighScores::scores[level][i].first : "-";
		playerCol->addChild<UIText>(playerName, Theme::StatsText)->setLayout({.padding = glm::vec2(5.f)});
	}

	auto timeCol = table->addChild<UIVerticalList>(0.f, 0.f);
	timeCol->setLayout({.widthMode = SizingMode::Absolute, .width = 110.f});
	timeCol->addChild<UIText>("Time", Theme::PrimaryTextCentred)->setLayout({.padding = glm::vec2(5.f)});

	for (int i = 0; i < 5; i++) {
		std::string playerScore = (HighScores::scores[level].size() > i) ? formatTime(HighScores::scores[level][i].second) : "--:--.--";
		timeCol->addChild<UIText>(playerScore, Theme::StatsTextCentred)->setLayout({.padding = glm::vec2(5.f)});
	}
}