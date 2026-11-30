#include "system/Cursor.h"

#include "opengl/Shader.h"


void CursorVertex::setupLayout() {
	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(CursorVertex), (void*)offsetof(CursorVertex, pos));
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(CursorVertex), (void*)offsetof(CursorVertex, uv));
	glEnableVertexAttribArray(1);
}


std::unique_ptr<Texture> Cursor::textures[(int)Style::COUNT];

void Cursor::loadTextures() {
#if defined(CUSTOM_CURSORS)
	textures[(int)Style::Arrow           ] = std::make_unique<Texture>("cursors/arrow.png"           , false, true);
	textures[(int)Style::PointingHand    ] = std::make_unique<Texture>("cursors/hand.png"            , false, true);
	textures[(int)Style::Text            ] = std::make_unique<Texture>("cursors/text.png"            , false, true);
	textures[(int)Style::HorizontalResize] = std::make_unique<Texture>("cursors/horizontalResize.png", false, true);
	textures[(int)Style::VerticalResize  ] = std::make_unique<Texture>("cursors/verticalResize.png"  , false, true);
#endif
	textures[(int)Style::DynamicResize   ] = std::make_unique<Texture>("cursors/resize.png"          , false, true);
}


std::vector<CursorVertex> Cursor::vertices;
std::vector<Index> Cursor::indices;
std::unique_ptr<Mesh<CursorVertex>> Cursor::mesh;

void Cursor::drawDynamic(float size, glm::vec2 pos, glm::vec2 screenSize) const {

}