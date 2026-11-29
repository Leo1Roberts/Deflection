#ifndef THEME_H
#define THEME_H

#include "ui/UIStyle.h"


namespace Theme {
    // ==========================================
    // 1. TEXT STYLES
    // ==========================================

    constexpr TextStyle PrimaryText = {
        .font = FontId::Bahnschrift,
        .fontSize = 24.f,
        .color = Color::TextLight,
        .alignHorizontal = TextAlignHorizontal::Left,
        .alignVertical = TextAlignVertical::Middle
    };
    constexpr TextStyle PrimaryTextCentred = {
        .font = FontId::Bahnschrift,
        .fontSize = 24.f,
        .color = Color::TextLight,
        .alignHorizontal = TextAlignHorizontal::Centre,
        .alignVertical = TextAlignVertical::Middle
    };

    constexpr TextStyle StatsText = {
        .font = FontId::CourierNew, // Monospace ensures numbers stay perfectly aligned
        .fontSize = 24.f,
        .color = Color::BrightGreen,
        .alignHorizontal = TextAlignHorizontal::Left,
        .alignVertical = TextAlignVertical::Middle
    };
    constexpr TextStyle StatsTextCentred = {
        .font = FontId::CourierNew, // Monospace ensures numbers stay perfectly aligned
        .fontSize = 24.f,
        .color = Color::BrightGreen,
        .alignHorizontal = TextAlignHorizontal::Centre,
        .alignVertical = TextAlignVertical::Middle
    };

    constexpr TextStyle TitleText = {
        .font = FontId::Bahnschrift,
        .fontSize = 42.f,
        .color = Color::TextLight,
        .alignHorizontal = TextAlignHorizontal::Centre,
        .alignVertical = TextAlignVertical::Middle
    };


    // ==========================================
    // 2. PANEL STYLES
    // ==========================================

    constexpr PanelStyle PrimaryPanel = {
        .fillColor = Color::PanelFill,
        .strokeColor = Color::BrightGreen,
        .cornerRadius = 0.f,          // Square corners
        .strokeWidth = 2.f
    };


    // ==========================================
    // 3. BUTTON STYLES
    // ==========================================

    // Standard interactive button (Pill shape)
    constexpr ButtonStyle PrimaryButton = {
        .normalPanel = {
            .fillColor = Color::DimGreen,
            .strokeColor = Color::BrightGreen,
            .cornerRadius = std::numeric_limits<float>::max(),
            .strokeWidth = 1.5f
        },
        .hoveredPanel = {
            .fillColor = Color::BrightGreen,
            .strokeColor = Color::BrightGreen,
            .cornerRadius = std::numeric_limits<float>::max(),
            .strokeWidth = 2.f
        },
        .pressedPanel = {
            .fillColor = Color::PressedGreen,
            .strokeColor = Color::BrightGreen,
            .cornerRadius = std::numeric_limits<float>::max(),
            .strokeWidth = 1.5f
        },
        .disabledPanel = {
            .fillColor = Color::SpaceBlack,
            .strokeColor = Color::DimGreen,
            .cornerRadius = std::numeric_limits<float>::max(),
            .strokeWidth = 1.f
        },
        .normalText = { .font = FontId::Bahnschrift, .fontSize = 20.f, .color = Color::BrightGreen, .alignHorizontal = TextAlignHorizontal::Centre, .alignVertical = TextAlignVertical::Middle },
        .hoveredText = { .font = FontId::Bahnschrift, .fontSize = 20.f, .color = Color::TextDark,   .alignHorizontal = TextAlignHorizontal::Centre, .alignVertical = TextAlignVertical::Middle },
        .pressedText = { .font = FontId::Bahnschrift, .fontSize = 20.f, .color = Color::BrightGreen, .alignHorizontal = TextAlignHorizontal::Centre, .alignVertical = TextAlignVertical::Middle },
        .disabledText = { .font = FontId::Bahnschrift, .fontSize = 20.f, .color = Color::DimGreen,   .alignHorizontal = TextAlignHorizontal::Centre, .alignVertical = TextAlignVertical::Middle }
    };

    // SecondaryButton: Brighter normal state, text matches stroke colour and both brighten together on hover
    constexpr ButtonStyle SecondaryButton = {
        .normalPanel = {
            .fillColor = col(0, 0, 0, 0),
            .strokeColor = col(0, 140, 75, 255), // Slightly brighter than DimGreen, sits comfortably against space black
            .cornerRadius = std::numeric_limits<float>::max(),
            .strokeWidth = 1.5f
        },
        .hoveredPanel = {
            .fillColor = Color::PanelHover,
            .strokeColor = Color::BrightGreen,   // Matches PrimaryButton hover/normal stroke
            .cornerRadius = std::numeric_limits<float>::max(),
            .strokeWidth = 2.f
        },
        .pressedPanel = {
            .fillColor = Color::DimGreen,
            .strokeColor = Color::BrightGreen,
            .cornerRadius = std::numeric_limits<float>::max(),
            .strokeWidth = 1.5f
        },
        .disabledPanel = {
            .fillColor = col(0, 0, 0, 0),
            .strokeColor = Color::SpaceBlack,
            .cornerRadius = std::numeric_limits<float>::max(),
            .strokeWidth = 1.f
        },
        .normalText = { .font = FontId::Bahnschrift, .fontSize = 18.f, .color = col(0, 140, 75, 255), .alignHorizontal = TextAlignHorizontal::Centre, .alignVertical = TextAlignVertical::Middle },
        .hoveredText = { .font = FontId::Bahnschrift, .fontSize = 18.f, .color = Color::BrightGreen,     .alignHorizontal = TextAlignHorizontal::Centre, .alignVertical = TextAlignVertical::Middle },
        .pressedText = { .font = FontId::Bahnschrift, .fontSize = 18.f, .color = Color::BrightGreen,     .alignHorizontal = TextAlignHorizontal::Centre, .alignVertical = TextAlignVertical::Middle },
        .disabledText = { .font = FontId::Bahnschrift, .fontSize = 18.f, .color = Color::DimGreen,        .alignHorizontal = TextAlignHorizontal::Centre, .alignVertical = TextAlignVertical::Middle }
    };

    // BigButton: A scaled-up variant sharing PrimaryButton's exact styling structure
    constexpr ButtonStyle BigButton = {
        .normalPanel = {
            .fillColor = Color::DimGreen,
            .strokeColor = Color::BrightGreen,
            .cornerRadius = std::numeric_limits<float>::max(),
            .strokeWidth = 2.f
        },
        .hoveredPanel = {
            .fillColor = Color::BrightGreen,
            .strokeColor = Color::BrightGreen,
            .cornerRadius = std::numeric_limits<float>::max(),
            .strokeWidth = 2.5f
        },
        .pressedPanel = {
            .fillColor = Color::PressedGreen,
            .strokeColor = Color::BrightGreen,
            .cornerRadius = std::numeric_limits<float>::max(),
            .strokeWidth = 2.f
        },
        .disabledPanel = {
            .fillColor = Color::SpaceBlack,
            .strokeColor = Color::DimGreen,
            .cornerRadius = std::numeric_limits<float>::max(),
            .strokeWidth = 1.f
        },
        .normalText = { .font = FontId::Bahnschrift, .fontSize = 40.f, .color = Color::BrightGreen, .alignHorizontal = TextAlignHorizontal::Centre, .alignVertical = TextAlignVertical::Middle },
        .hoveredText = { .font = FontId::Bahnschrift, .fontSize = 40.f, .color = Color::TextDark,   .alignHorizontal = TextAlignHorizontal::Centre, .alignVertical = TextAlignVertical::Middle },
        .pressedText = { .font = FontId::Bahnschrift, .fontSize = 40.f, .color = Color::BrightGreen, .alignHorizontal = TextAlignHorizontal::Centre, .alignVertical = TextAlignVertical::Middle },
        .disabledText = { .font = FontId::Bahnschrift, .fontSize = 40.f, .color = Color::DimGreen,   .alignHorizontal = TextAlignHorizontal::Centre, .alignVertical = TextAlignVertical::Middle }
    };

    constexpr ButtonStyle TitleButton = {
        .normalPanel = {
            .fillColor = Color::SpaceBlack,
            .strokeColor = Color::BrightGreen,
            .cornerRadius = 0.f,
            .strokeWidth = 2.f
        },
        .hoveredPanel = {
            .fillColor = Color::DimGreen,
            .strokeColor = Color::BrightGreen,
            .cornerRadius = 0.f,
            .strokeWidth = 2.5f
        },
        .pressedPanel = {
            .fillColor = Color::BrightGreen,
            .strokeColor = Color::HoverGreen,
            .cornerRadius = 0.f,
            .strokeWidth = 2.f
        },
        .disabledPanel = {
            .fillColor = Color::SpaceBlack,
            .strokeColor = Color::DimGreen,
            .cornerRadius = 0.f,
            .strokeWidth = 1.f
        },
        .normalText = { .font = FontId::Bahnschrift, .fontSize = 22.f, .color = Color::BrightGreen, .alignHorizontal = TextAlignHorizontal::Centre, .alignVertical = TextAlignVertical::Middle },
        .hoveredText = { .font = FontId::Bahnschrift, .fontSize = 22.f, .color = Color::TextLight,  .alignHorizontal = TextAlignHorizontal::Centre, .alignVertical = TextAlignVertical::Middle },
        .pressedText = { .font = FontId::Bahnschrift, .fontSize = 22.f, .color = Color::TextDark,   .alignHorizontal = TextAlignHorizontal::Centre, .alignVertical = TextAlignVertical::Middle },
        .disabledText = { .font = FontId::Bahnschrift, .fontSize = 22.f, .color = Color::DimGreen,   .alignHorizontal = TextAlignHorizontal::Centre, .alignVertical = TextAlignVertical::Middle }
    };


    // ==========================================
    // 4. TEXT BOX STYLES
    // ==========================================

    constexpr TextBoxStyle PrimaryTextBox = {
        .normalPanel = {
            .fillColor = Color::SpaceBlack,
            .strokeColor = Color::DimGreen,
            .cornerRadius = std::numeric_limits<float>::max(),
            .strokeWidth = 1.5f
        },
        .hoveredPanel = {
            .fillColor = Color::SpaceBlack,
            .strokeColor = Color::BrightGreen,
            .cornerRadius = std::numeric_limits<float>::max(),
            .strokeWidth = 1.5f
        },
        .focusedPanel = {
            .fillColor = Color::PanelFill,
            .strokeColor = Color::BrightGreen,
            .cornerRadius = std::numeric_limits<float>::max(),
            .strokeWidth = 2.5f
        },
        .disabledPanel = {
            .fillColor = Color::SpaceBlack,
            .strokeColor = col(20, 25, 22),
            .cornerRadius = std::numeric_limits<float>::max(),
            .strokeWidth = 1.f
        },
        .normalText = { .font = FontId::CourierNew, .fontSize = 20.f, .color = Color::TextLight, .alignHorizontal = TextAlignHorizontal::Left, .alignVertical = TextAlignVertical::Middle },
        .hoveredText = { .font = FontId::CourierNew, .fontSize = 20.f, .color = Color::TextLight, .alignHorizontal = TextAlignHorizontal::Left, .alignVertical = TextAlignVertical::Middle },
        .focusedText = { .font = FontId::CourierNew, .fontSize = 20.f, .color = Color::BrightGreen, .alignHorizontal = TextAlignHorizontal::Left, .alignVertical = TextAlignVertical::Middle },
        .disabledText = { .font = FontId::CourierNew, .fontSize = 20.f, .color = Color::DimGreen,  .alignHorizontal = TextAlignHorizontal::Left, .alignVertical = TextAlignVertical::Middle },
        .cursor = { .fillColor = Color::CursorGreen, .strokeColor = Color::Transparent, .cornerRadius = 0.f, .strokeWidth = 0.f },
        .highlight = { .fillColor = Color::Highlight, .strokeColor = Color::Transparent, .cornerRadius = 2.f, .strokeWidth = 0.f }
    };

    // TitleTextBox: Text colours reversed (BrightGreen normally, pale TextLight when focused/editing)
    constexpr TextBoxStyle TitleTextBox = {
        .normalPanel = {
            .fillColor = Color::SpaceBlack,
            .strokeColor = Color::DimGreen,
            .cornerRadius = 0.f,
            .strokeWidth = 2.f
        },
        .hoveredPanel = {
            .fillColor = Color::SpaceBlack,
            .strokeColor = Color::BrightGreen,
            .cornerRadius = 0.f,
            .strokeWidth = 2.f
        },
        .focusedPanel = {
            .fillColor = Color::PanelFill,
            .strokeColor = Color::BrightGreen,
            .cornerRadius = 0.f,
            .strokeWidth = 2.5f
        },
        .disabledPanel = {
            .fillColor = Color::SpaceBlack,
            .strokeColor = col(20, 25, 22),
            .cornerRadius = 0.f,
            .strokeWidth = 1.f
        },
        .normalText = { .font = FontId::Bahnschrift, .fontSize = 42.f, .color = Color::TextLight, .alignHorizontal = TextAlignHorizontal::Left, .alignVertical = TextAlignVertical::Middle },
        .hoveredText = { .font = FontId::Bahnschrift, .fontSize = 42.f, .color = Color::TextLight, .alignHorizontal = TextAlignHorizontal::Left, .alignVertical = TextAlignVertical::Middle },
        .focusedText = { .font = FontId::Bahnschrift, .fontSize = 42.f, .color = Color::TextLight,  .alignHorizontal = TextAlignHorizontal::Left, .alignVertical = TextAlignVertical::Middle },
        .disabledText = { .font = FontId::Bahnschrift, .fontSize = 42.f, .color = Color::DimGreen,    .alignHorizontal = TextAlignHorizontal::Left, .alignVertical = TextAlignVertical::Middle },
        .cursor = { .fillColor = Color::CursorGreen, .strokeColor = Color::Transparent, .cornerRadius = 0.f, .strokeWidth = 0.f },
        .highlight = { .fillColor = Color::Highlight, .strokeColor = Color::Transparent, .cornerRadius = 0.f, .strokeWidth = 0.f }
    };
}


#endif // THEME_H
