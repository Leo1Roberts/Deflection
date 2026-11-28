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

GameScreen::GameScreen(int levelNumber, const std::function<void()>& enterLobbyCallback, const std::string& playerName)
	: enterLobbyCallback(enterLobbyCallback), level(std::make_unique<Level>(levelNumber)),
	  playerName(playerName) {
	auto list = uiManager.addNode<UIVerticalList>(5.f, 0.f);
	list->setLayout({
		.anchor = Anchor::TopRight,
		.widthMode = SizingMode::Wrap,
		.heightMode = SizingMode::Wrap,
		.margin = glm::vec2(5.f)
	});
	
	fuel = list->addChild<UIText>("", TextStyle{.color = Color::SoftGreen});
	fuel->setLayout({
		.anchor = Anchor::TopRight,
		.widthMode = SizingMode::Wrap,
		.heightMode = SizingMode::Wrap,
	});
	speed = list->addChild<UIText>("", TextStyle{.color = Color::SoftGreen});
	speed->setLayout({
		.anchor = Anchor::TopRight,
		.widthMode = SizingMode::Wrap,
		.heightMode = SizingMode::Wrap,
	});

	time = uiManager.addNode<UIText>("", TextStyle{.color = Color::SoftGreen});
	time->setLayout({
		.anchor = Anchor::TopLeft,
		.widthMode = SizingMode::Wrap,
		.heightMode = SizingMode::Wrap,
		.margin = glm::vec2(5.f)
	});

	levelName = uiManager.addNode<UIText>("Level " + std::to_string(levelNumber), TextStyle{.color = Color::White});
	levelName->setLayout({
		.anchor = Anchor::TopCentre,
		.widthMode = SizingMode::Wrap,
		.heightMode = SizingMode::Wrap,
		.margin = glm::vec2(5.f)
	});


	levelCompleteDisplay = uiManager.addNode<UIPanel>();
	levelCompleteDisplay->setLayout({
		.anchor = Anchor::Centre,
		.widthMode  = SizingMode::Absolute, .width  = 400.f,
		.heightMode = SizingMode::Absolute, .height = 400.f,
		.padding = glm::vec2(10.f)
	});

	auto l = levelCompleteDisplay->addChild<UIVerticalList>(10.f, 0.f);
	l->setLayout({
		.anchor = Anchor::TopCentre,
		.widthMode  = SizingMode::Wrap,
		.heightMode = SizingMode::Wrap,
	});

	auto levelCompleteLabel = l->addChild<UIText>("Level Complete!", TextStyle{
		.fontSize = 30.f,
	});
	levelCompleteLabel->setLayout({
		.anchor = Anchor::Centre,
		.widthMode  = SizingMode::Wrap,
		.heightMode = SizingMode::Wrap,
	});

	finalTimeText = l->addChild<UIText>("", TextStyle{
		.font = FontId::CourierNew,
		.fontSize = 40.f,
		.color = Color::SoftGreen,
	});
	finalTimeText->setLayout({
		.anchor = Anchor::Centre,
		.widthMode  = SizingMode::Wrap,
		.heightMode = SizingMode::Wrap,
	});


	auto l2 = levelCompleteDisplay->addChild<UIHorizontalList>(10.f, 0.f);
	l2->setLayout({
		.anchor = Anchor::BottomCentre,
		.widthMode  = SizingMode::Wrap,
		.heightMode = SizingMode::Wrap,
	});

	auto retry = l2->addChild<UIButton>("Retry", Theme::PrimaryButton);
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
		level = std::make_unique<Level>((level->number) % 99 + 1);
		levelName->setText("Level " + std::to_string(level->number));
		restart();
	});

	auto lobby = l2->addChild<UIButton>("Return to lobby", Theme::PrimaryButton);
	lobby->setLayout({
		.anchor = Anchor::Centre,
		.widthMode  = SizingMode::Wrap,
		.heightMode = SizingMode::Wrap,
		.padding = glm::vec2(10.f)
	});
	lobby->setTextLayout({
		.widthMode  = SizingMode::Wrap,
		.heightMode = SizingMode::Wrap,
	});
	lobby->setOnTrigger([enterLobbyCallback] { enterLobbyCallback(); });

	levelCompleteDisplay->deactivate();


	levelFailedDisplay = uiManager.addNode<UIPanel>();
	levelFailedDisplay->setLayout({
		.anchor = Anchor::Centre,
		.widthMode  = SizingMode::Absolute, .width  = 400.f,
		.heightMode = SizingMode::Absolute, .height = 400.f,
		.padding = glm::vec2(10.f)
	});

	auto levelFailedLabel = levelFailedDisplay->addChild<UIText>("You Crashed", TextStyle{
		.fontSize = 30.f,
	});
	levelFailedLabel->setLayout({
		.anchor = Anchor::TopCentre,
		.widthMode  = SizingMode::Wrap,
		.heightMode = SizingMode::Wrap,
	});


	auto l3 = levelFailedDisplay->addChild<UIHorizontalList>(10.f, 0.f);
	l3->setLayout({
		.anchor = Anchor::BottomCentre,
		.widthMode  = SizingMode::Wrap,
		.heightMode = SizingMode::Wrap,
	});

	auto retry2 = l3->addChild<UIButton>("Retry", Theme::PrimaryButton);
	retry2->setLayout({
		.anchor = Anchor::Centre,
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

	auto lobby2 = l3->addChild<UIButton>("Return to lobby", Theme::PrimaryButton);
	lobby2->setLayout({
		.anchor = Anchor::Centre,
		.widthMode  = SizingMode::Wrap,
		.heightMode = SizingMode::Wrap,
		.padding = glm::vec2(10.f)
	});
	lobby2->setTextLayout({
		.widthMode  = SizingMode::Wrap,
		.heightMode = SizingMode::Wrap,
	});
	lobby2->setOnTrigger([enterLobbyCallback] { enterLobbyCallback(); });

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
		if (key->action == KeyAction::Down && key->chord.code == KeyCode::Escape) {
			enterLobbyCallback();
		}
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
						HighScores::add(level->number, playerName, timer);
					} else {
						status = Status::Crashed;
						levelFailedDisplay->activate();
					}
				}
			}

			accumulator -= PHYSICS_TIMESTEP;
		}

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
