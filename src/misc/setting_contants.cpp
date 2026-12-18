#include "setting_contants.h"

using namespace godot;

const StringName SettingContants::ShowDecalBubble() { return "terraBrush/brushes/show_decal_bubble"; }
const StringName SettingContants::DecalColor() { return "terraBrush/brushes/decal_color"; }
const StringName SettingContants::CustomBrushesFolder() { return "terraBrush/brushes/custom_brushes_folder"; }
const StringName SettingContants::SculptingMultiplier() { return "terraBrush/brushes/sculpting_multiplier"; }
const StringName SettingContants::SmoothingMultiplier() { return "terraBrush/brushes/smoothing_multiplier"; }
const StringName SettingContants::IconsColor() { return "terraBrush/interface/icons_color"; }
const StringName SettingContants::AutoDetectTextures() { return "terraBrush/interface/auto_detect_textures"; }
const StringName SettingContants::RampToolSmoothPasses() { return "terraBrush/brushes/ramp_tool_smooth_passes"; }
const StringName SettingContants::ShowKeybindsOverlay() { return "terraBrush/interface/show_keybinds_overlay"; }
const StringName SettingContants::KeybindsOverlayFontSize() { return "terraBrush/interface/keybinds_overlay_font_size"; }

const bool SettingContants::ShowDecalBubbleDefaultValue() { return true; }
const Color SettingContants::DecalColorDefaultValue() { return Color::html("#244ab580"); }
const StringName SettingContants::CustomBrushesFolderDefaultValue() { return "res://TerraBrush_CustomBrushes"; }
const int SettingContants::SculptingMultiplierDefaultValue() { return 10; }
const int SettingContants::SmoothingMultiplierDefaultValue() { return 2; }
const Color SettingContants::IconsColorDefaultValue() { return Color::html("#00151F"); }
const bool SettingContants::AutoDetectTexturesDefaultValue() { return true; }
const int SettingContants::RampToolSmoothPassesDefaultValue() { return 2; }
const bool SettingContants::ShowKeybindsOverlayDefaultValue() { return true; }
const int SettingContants::KeybindsOverlayFontSizeDefaultValue() { return 10; }
