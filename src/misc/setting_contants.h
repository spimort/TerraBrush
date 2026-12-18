#ifndef SETTING_CONTANTS_H
#define SETTING_CONTANTS_H

#include <godot_cpp/core/class_db.hpp>

using namespace godot;

class SettingContants {
    public:
        const static StringName ShowDecalBubble();
        const static StringName DecalColor();
        const static StringName CustomBrushesFolder();
        const static StringName SculptingMultiplier();
        const static StringName SmoothingMultiplier();
        const static StringName IconsColor();
        const static StringName AutoDetectTextures();
        const static StringName RampToolSmoothPasses();
        const static StringName ShowKeybindsOverlay();
        const static StringName KeybindsOverlayFontSize();

        const static bool ShowDecalBubbleDefaultValue();
        const static Color DecalColorDefaultValue();
        const static StringName CustomBrushesFolderDefaultValue();
        const static int SculptingMultiplierDefaultValue();
        const static int SmoothingMultiplierDefaultValue();
        const static Color IconsColorDefaultValue();
        const static bool AutoDetectTexturesDefaultValue();
        const static int RampToolSmoothPassesDefaultValue();
        const static bool ShowKeybindsOverlayDefaultValue();
        const static int KeybindsOverlayFontSizeDefaultValue();
};
#endif
