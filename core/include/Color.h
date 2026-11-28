#ifndef COLORS_H
#define COLORS_H

#include "TypeAlias.h"

#include <glm/glm.hpp>

struct col {
	byte r = 0, g = 0, b = 0, a = 0;

	constexpr col() = default;
	constexpr col(byte r, byte g, byte b, byte a = 255)
		: r(r), g(g), b(b), a(a) {}
	constexpr col(const col& color, float alpha)
		: r(color.r), g(color.g), b(color.b), a((byte)(alpha * 255.f)) {}
	constexpr col(const glm::vec3& v)
		: r((byte)(v.r * 255.f)), g((byte)(v.g * 255.f)), b((byte)(v.b * 255.f)), a(255) {}
	constexpr col(const glm::vec4& v)
		: r((byte)(v.r * 255.f)), g((byte)(v.g * 255.f)), b((byte)(v.b * 255.f)), a((byte)(v.a * 255.f)) {}

	operator glm::vec3() const { return glm::vec3(r, g, b) / 255.f; }
	operator glm::vec4() const { return glm::vec4(r, g, b, a) / 255.f; }

	bool operator==(const col&) const = default;
};

namespace Color {
	constexpr col Transparent = col(0, 0, 0, 0);
	constexpr col Black = col(0, 0, 0);
	constexpr col White = col(255, 255, 255);

	constexpr col SpaceBlack    = col(5, 10, 8, 255);       // Deep space dark with a hint of green
	constexpr col PanelFill     = col(12, 24, 18, 230);     // Dark translucent panel background
	constexpr col PanelHover    = col(18, 36, 26, 240);     // Slightly lighter panel on hover
	constexpr col BrightGreen   = col(0, 255, 136, 255);    // Vibrant sci-fi neon green (primary accent)
	constexpr col HoverGreen    = col(80, 255, 170, 255);   // Lighter bright green for hover states
	constexpr col PressedGreen  = col(0, 180, 95, 255);     // Darker compressed green
	constexpr col DimGreen      = col(0, 100, 55, 255);     // Muted green for secondary/disabled elements
	constexpr col TextDark      = col(5, 12, 8, 255);       // Dark text for bright-filled elements
	constexpr col TextLight     = col(220, 255, 235, 255);  // Soft pale green-white for body text
	constexpr col CursorGreen   = col(0, 255, 136, 255);    // Input cursor color
	constexpr col Highlight     = col(0, 255, 136, 90);     // Text selection highlight (with alpha)
}

#endif // COLORS_H
