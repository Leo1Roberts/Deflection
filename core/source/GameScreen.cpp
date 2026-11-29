#include "GameScreen.h"

#include "PhysicsConstants.h"
#define GLM_ENABLE_EXPERIMENTAL
#include "HighScores.h"
#include "glm/gtx/norm.hpp"
#include "opengl/Shader.h"
#include "ui/Theme.h"
#include "ui/UIList.h"
#include "ui/UIButton.h"
#include "utilities/MatrixUtilities.h"


class UIButton;

GameScreen::GameScreen(int levelNumber, const std::function<void(int)>& enterLobbyCallback, const std::string& playerName)
	: enterLobbyCallback(enterLobbyCallback), level(std::make_unique<Level>(levelNumber)),
	  playerName(playerName) {
	auto list = uiManager.addNode<UIVerticalList>(5.f, 0.f);
	list->setLayout({
		.anchor = Anchor::TopRight,
		.widthMode = SizingMode::Wrap,
		.heightMode = SizingMode::Wrap,
		.margin = glm::vec2(15.f)
	});
	
	fuel = list->addChild<UIText>("", Theme::StatsText);
	fuel->setLayout({
		.anchor = Anchor::TopRight,
		.widthMode = SizingMode::Wrap,
		.heightMode = SizingMode::Wrap,
	});
	speed = list->addChild<UIText>("", Theme::StatsText);
	speed->setLayout({
		.anchor = Anchor::TopRight,
		.widthMode = SizingMode::Wrap,
		.heightMode = SizingMode::Wrap,
	});

	time = uiManager.addNode<UIText>("", Theme::StatsText);
	time->setLayout({
		.anchor = Anchor::TopLeft,
		.widthMode = SizingMode::Wrap,
		.heightMode = SizingMode::Wrap,
		.margin = glm::vec2(15.f)
	});

	levelName = uiManager.addNode<UIText>("Level " + std::to_string(levelNumber), Theme::PrimaryText);
	levelName->setLayout({
		.anchor = Anchor::TopCentre,
		.widthMode = SizingMode::Wrap,
		.heightMode = SizingMode::Wrap,
		.margin = glm::vec2(15.f)
	});


	levelCompleteDisplay = uiManager.addNode<UIPanel>(Theme::PrimaryPanel);
	levelCompleteDisplay->setLayout({
		.anchor = Anchor::Centre,
		.widthMode  = SizingMode::Absolute, .width  = 470.f,
		.heightMode = SizingMode::Absolute, .height = 430.f,
		.padding = glm::vec2(10.f)
	});

	auto l = levelCompleteDisplay->addChild<UIVerticalList>(10.f, 0.f);
	l->setLayout({
		.anchor = Anchor::TopCentre,
		.widthMode  = SizingMode::Wrap,
		.heightMode = SizingMode::Wrap,
	});

	auto levelCompleteLabel = l->addChild<UIText>("Level Complete!", Theme::TitleText);
	levelCompleteLabel->setLayout({
		.anchor = Anchor::Centre,
		.widthMode  = SizingMode::Wrap,
		.heightMode = SizingMode::Wrap,
	});

	finalTimeText = l->addChild<UIText>("", Theme::TitleText);
	finalTimeText->setLayout({
		.anchor = Anchor::Centre,
		.widthMode  = SizingMode::Wrap,
		.heightMode = SizingMode::Wrap,
	});

	messageText = l->addChild<UIText>("", Theme::PrimaryText);
	messageText->setLayout({
		.anchor = Anchor::Centre,
		.widthMode  = SizingMode::Wrap,
		.heightMode = SizingMode::Wrap,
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

	auto l2 = levelCompleteDisplay->addChild<UIHorizontalList>(20.f, 0.f);
	l2->setLayout({
		.anchor = Anchor::BottomRight,
		.widthMode  = SizingMode::Wrap,
		.heightMode = SizingMode::Wrap,
	});

	auto retry = l2->addChild<UIButton>("Retry", Theme::SecondaryButton);
	retry->setLayout({
		.anchor = Anchor::Centre,
		.widthMode  = SizingMode::Wrap,
		.heightMode = SizingMode::Wrap,
		.padding = glm::vec2(10.f)
	});
	retry->setTextLayout({
		.widthMode  = SizingMode::Wrap,
		.heightMode = SizingMode::Wrap,
	});
	retry->setOnTrigger([this] {
		levelCompleteDisplay->deactivate();
		restart();
	});

	auto next = l2->addChild<UIButton>("Next Level", Theme::PrimaryButton);
	next->setLayout({
		.anchor = Anchor::Centre,
		.widthMode  = SizingMode::Wrap,
		.heightMode = SizingMode::Wrap,
		.padding = glm::vec2(10.f)
	});
	next->setTextLayout({
		.widthMode  = SizingMode::Wrap,
		.heightMode = SizingMode::Wrap,
	});
	next->setOnTrigger([this] {
		levelCompleteDisplay->deactivate();
		level = std::make_unique<Level>((level->number + 1) % 100);
		levelName->setText("Level " + std::to_string(level->number));
		restart();
	});

	auto lobby = levelCompleteDisplay->addChild<UIButton>("Return to lobby", Theme::SecondaryButton);
	lobby->setLayout({
		.anchor = Anchor::BottomLeft,
		.widthMode  = SizingMode::Wrap,
		.heightMode = SizingMode::Wrap,
		.padding = glm::vec2(10.f)
	});
	lobby->setTextLayout({
		.widthMode  = SizingMode::Wrap,
		.heightMode = SizingMode::Wrap,
	});
	lobby->setOnTrigger([this, enterLobbyCallback] { enterLobbyCallback(level->number); });

	levelCompleteDisplay->deactivate();


	levelFailedDisplay = uiManager.addNode<UIPanel>(Theme::PrimaryPanel);
	levelFailedDisplay->setLayout({
		.anchor = Anchor::Centre,
		.widthMode  = SizingMode::Absolute, .width  = 300.f,
		.heightMode = SizingMode::Absolute, .height = 200.f,
		.padding = glm::vec2(20.f)
	});

	auto levelFailedLabel = levelFailedDisplay->addChild<UIText>("You crashed!", Theme::TitleText);
	levelFailedLabel->setLayout({
		.anchor = Anchor::TopCentre,
		.widthMode  = SizingMode::Wrap,
		.heightMode = SizingMode::Wrap,
	});


	auto retry2 = levelFailedDisplay->addChild<UIButton>("Retry", Theme::PrimaryButton);
	retry2->setLayout({
		.anchor = Anchor::BottomRight,
		.widthMode  = SizingMode::Wrap,
		.heightMode = SizingMode::Wrap,
		.padding = glm::vec2(10.f)
	});
	retry2->setTextLayout({
		.widthMode  = SizingMode::Wrap,
		.heightMode = SizingMode::Wrap,
	});
	retry2->setOnTrigger([this] {
		levelFailedDisplay->deactivate();
		restart();
	});

	auto lobby2 = levelFailedDisplay->addChild<UIButton>("Return to lobby", Theme::SecondaryButton);
	lobby2->setLayout({
		.anchor = Anchor::BottomLeft,
		.widthMode  = SizingMode::Wrap,
		.heightMode = SizingMode::Wrap,
		.padding = glm::vec2(10.f)
	});
	lobby2->setTextLayout({
		.widthMode  = SizingMode::Wrap,
		.heightMode = SizingMode::Wrap,
	});
	lobby2->setOnTrigger([this, enterLobbyCallback] { enterLobbyCallback(level->number); });

	levelFailedDisplay->deactivate();


	restart();
}


glm::vec2 p = {0, 0};
void GameScreen::processEvent(const Event& event) {
	if (uiManager.processEvent(event))
		return;

	if (auto pointer = std::get_if<PointerEvent>(&event)) {
		if (pointer->action == PointerAction::StartDrag)
			p = pointer->position;
		else if (pointer->action == PointerAction::Drag) {
			float radPerPix = 6.f / (float)width;
			auto diff = pointer->position - p;
			camera.rotateHeading(-diff.x * radPerPix);
			camera.rotatePitch(diff.y * radPerPix);
			p = pointer->position;
		}
	} else if (auto key = std::get_if<KeyEvent>(&event)) {
		if (key->action == KeyAction::Down && key->chord.code == KeyCode::Escape)
			enterLobbyCallback(level->number);
	}

	ship.processEvent(event);
}

void GameScreen::update(microseconds dt) {
	if (status == Status::Active) {
		accumulator += toSeconds(dt);
		timer += dt;

		while (accumulator >= PHYSICS_TIMESTEP) {
			for (const auto& planet : level->planets) {
				auto diff = planet.position - ship.position;
				float r2 = length2(diff);
				ship.totalForce += diff * (G * ship.mass * planet.mass / (r2 * std::sqrt(r2)));
			}

			ship.applyForces();

			for (const auto& planet : level->planets) {
				if (length2(planet.position - ship.position) <= planet.radius * planet.radius) {
					ship.velocity = glm::vec3(0.f);
					if (planet.home) {
						status = Status::Completed;
						levelCompleteDisplay->activate();
						finalTimeText->setText(formatTime(timer));
						int pos = HighScores::add(level->number, playerName, timer);
						switch (pos) {
							case -1:
								messageText->setText("No improvement");
								break;
							case 0:
								messageText->setText("<< NEW WORLD RECORD >>");
								break;
							default:
								messageText->setText("Personal Best!");
						}
						fillTable(level->number, pos);
						goto breakOut;
					}

					status = Status::Crashed;
					levelFailedDisplay->activate();
					goto breakOut;
				}
			}

			accumulator -= PHYSICS_TIMESTEP;
		}

		breakOut:
		fuel->setText("Fuel: " + std::to_string((int)(100.f * ship.remainingFuelMass / Ship::fullFuelMass)) + "%");
		speed->setText("Speed: " + std::to_string((int)length(ship.velocity)));
		time->setText("Time: " + formatTime(timer));
	}

	uiManager.update(dt);
}

void GameScreen::render() {
	camera.setOrigin(ship.position);
	camera.update((float)width, (float)height);

#if defined(PLATFORM_DESKTOP)
	glEnable(GL_FRAMEBUFFER_SRGB);
#endif
	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LEQUAL);

	Shaders::object->use();

	Shaders::object->setVec3("uGroundColor", colorToLinear({25, 24, 22}));
	Shaders::object->setVec3("uSkyColor", colorToLinear({23, 23, 25}));
	Shaders::object->setVec3("uSunColor", colorToLinear({255, 255, 230}));
	Shaders::object->setMat4("uProjection", camera.getProjectionMatrix());
	Shaders::object->setVec3("uUpDirection", camera.getWorldToViewRotationMatrix() * glm::vec3(0, 0, 1));
	Shaders::object->setVec3("uSunDirection", camera.getWorldToViewRotationMatrix() * normalize(glm::vec3(-2, 2, 3))); // TODO: randomise

	drawObject(Meshes::ship.get(), Textures::white.get(),
		ship.position, ship.rotation);

	for (const Planet& planet : level->planets)
		drawObject(Meshes::planet.get(), planet.home ? Textures::blue.get() : Textures::white.get(),
			planet.position, glm::mat3(1), glm::vec3(planet.radius));

	glDisable(GL_DEPTH_TEST);
#if defined(PLATFORM_DESKTOP)
	glDisable(GL_FRAMEBUFFER_SRGB);
#endif

	uiManager.render();
}


void GameScreen::doResize() {
	uiManager.resize(width, height, dpiScale);

	camera.update((float)width, (float)height);
}


void GameScreen::drawObject(const Mesh<ObjectVertex> *model, const Texture *texture, glm::vec3 position, const glm::mat3 &rotation, glm::vec3 scale) const {
	auto worldMatrix = buildScaledWorldMatrix(rotation, position, scale);

	auto bodyToView = camera.getViewMatrix() * worldMatrix;
	Shaders::object->setMat4("uBodyToView", bodyToView);

	auto bodyToViewRotation = camera.getWorldToViewRotationMatrix() * rotation;
	Shaders::object->setMat3("uBodyToViewRot", bodyToViewRotation, false);

	texture->bind(0);
	model->draw();
}

void GameScreen::restart() {
	ship.reset();
	ship.position = level->shipStartingPosition;
	timer = 0;
	status = Status::Active;
	camera.reset();
}


void GameScreen::fillTable(int levelNo, int pos) {
	uiManager.removeAllChildrenOfNode(table);

	int lastDisplayed = std::max(std::min(pos + 2, (int)HighScores::scores[levelNo].size() - 1), 4);
	int firstDisplayed = lastDisplayed - 4;

	auto dim = Theme::StatsText;
	dim.color = Color::DimGreen;
	auto dimCentred = Theme::StatsTextCentred;
	dimCentred.color = Color::DimGreen;

	auto posCol = table->addChild<UIVerticalList>(0.f, 0.f);
	posCol->setLayout({.widthMode = SizingMode::Absolute, .width = 24.f});
	posCol->addChild<UIText>("#", Theme::PrimaryTextCentred)->setLayout({.padding = glm::vec2(5.f)});

	for (int i = firstDisplayed; i <= lastDisplayed; i++)
		posCol->addChild<UIText>(std::to_string(i + 1), HighScores::scores[levelNo][i].first==playerName?Theme::StatsTextCentred:dimCentred)->setLayout({.padding = glm::vec2(5.f)});

	auto playerCol = table->addChild<UIVerticalList>(0.f, 0.f);
	playerCol->setLayout({.widthMode = SizingMode::Absolute, .width = 250.f});
	playerCol->addChild<UIText>("Player", Theme::PrimaryText)->setLayout({.padding = glm::vec2(5.f)});

	for (int i = firstDisplayed; i <= lastDisplayed; i++) {
		std::string playerNombre = (HighScores::scores[levelNo].size() > i) ? HighScores::scores[levelNo][i].first : "-";
		playerCol->addChild<UIText>(playerNombre, HighScores::scores[levelNo][i].first==playerName?Theme::StatsText:dim)->setLayout({.padding = glm::vec2(5.f)});
	}

	auto timeCol = table->addChild<UIVerticalList>(0.f, 0.f);
	timeCol->setLayout({.widthMode = SizingMode::Absolute, .width = 110.f});
	timeCol->addChild<UIText>("Time", Theme::PrimaryTextCentred)->setLayout({.padding = glm::vec2(5.f)});

	for (int i = firstDisplayed; i <= lastDisplayed; i++) {
		std::string playerScore = (HighScores::scores[levelNo].size() > i) ? formatTime(HighScores::scores[levelNo][i].second) : "--:--.--";
		timeCol->addChild<UIText>(playerScore, HighScores::scores[levelNo][i].first==playerName?Theme::StatsTextCentred:dimCentred)->setLayout({.padding = glm::vec2(5.f)});
	}
}