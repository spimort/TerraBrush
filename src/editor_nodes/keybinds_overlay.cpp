#include "keybinds_overlay.h"
#include "../misc/keybind_manager.h"
#include "../misc/setting_contants.h"

#include <godot_cpp/classes/margin_container.hpp>
#include <godot_cpp/classes/panel_container.hpp>
#include <godot_cpp/classes/label.hpp>
#include <godot_cpp/classes/v_box_container.hpp>
#include <godot_cpp/classes/h_box_container.hpp>
#include <godot_cpp/classes/grid_container.hpp>
#include <godot_cpp/classes/button.hpp>
#include <godot_cpp/classes/style_box_flat.hpp>
#include <godot_cpp/classes/font_variation.hpp>
#include <godot_cpp/classes/project_settings.hpp>

using namespace godot;

void KeybindsOverlay::_bind_methods() {}

KeybindsOverlay::KeybindsOverlay() {}

KeybindsOverlay::~KeybindsOverlay() {}

void KeybindsOverlay::_ready() {
    int fontSize = ProjectSettings::get_singleton()->get_setting(SettingContants::KeybindsOverlayFontSize(), SettingContants::KeybindsOverlayFontSizeDefaultValue());

    Ref<StyleBoxFlat> panelStyle = memnew(StyleBoxFlat);
    panelStyle->set_bg_color(Color::html("#3a3a3a8d"));
    panelStyle->set_corner_radius_all(5);
    set("theme_override_styles/panel", panelStyle);

    MarginContainer *marginContainer = memnew(MarginContainer);
    marginContainer->set("theme_override_constants/margin_left", 5);
    marginContainer->set("theme_override_constants/margin_right", 5);
    marginContainer->set("theme_override_constants/margin_top", 5);
    marginContainer->set("theme_override_constants/margin_bottom", 5);
    add_child(marginContainer);

    GridContainer *gridContainer = memnew(GridContainer);
    gridContainer->set_columns(2);
    gridContainer->set("theme_override_constants/v_separation", -8);
    marginContainer->add_child(gridContainer);

    Ref<FontVariation> fontVariation = memnew(FontVariation);
    fontVariation->set_variation_embolden(1);

    Label *headerLabel = memnew(Label);
    headerLabel->set_text("Keybinds");
    headerLabel->set("theme_override_font_sizes/font_size", fontSize);
    headerLabel->set("theme_override_fonts/font", fontVariation);
    gridContainer->add_child(headerLabel);

    Label *headerKeyLabel = memnew(Label);
    headerKeyLabel->set_text("Keys");
    headerKeyLabel->set("theme_override_font_sizes/font_size", fontSize);
    headerKeyLabel->set("theme_override_fonts/font", fontVariation);
    headerKeyLabel->set_horizontal_alignment(HorizontalAlignment::HORIZONTAL_ALIGNMENT_RIGHT);
    gridContainer->add_child(headerKeyLabel);

    Ref<KeybindManager> manager = memnew(KeybindManager);
    for (String action : manager->get_actionNames()) {
        PackedStringArray parts = action.split("_");
        String title = "";
        for (String part : parts) {
            if (part != "terrabrush") {
                title += part.substr(0, 1).to_upper() + part.substr(1, part.length() - 1);
                title += " ";
            }
        }

        Label *keybindNameLabel = memnew(Label);
        keybindNameLabel->set_text(title);
        keybindNameLabel->set("theme_override_font_sizes/font_size", fontSize);
        gridContainer->add_child(keybindNameLabel);

        Label *keybindKeyLabel = memnew(Label);
        keybindKeyLabel->set_text(manager->describeKey(action));
        keybindKeyLabel->set("theme_override_font_sizes/font_size", fontSize);
        keybindKeyLabel->set_horizontal_alignment(HorizontalAlignment::HORIZONTAL_ALIGNMENT_RIGHT);
        gridContainer->add_child(keybindKeyLabel);
    }

    set_anchors_and_offsets_preset(Control::LayoutPreset::PRESET_BOTTOM_LEFT);
    set("offset_transform_enabled", true);
    set("offset_transform_position", Vector2(10, -10));
    set("offset_transform_visual_only", false);
}
