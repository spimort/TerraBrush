#ifndef KEYBINDS_OVERLAY_H
#define KEYBINDS_OVERLAY_H

#include <godot_cpp/classes/panel_container.hpp>

using namespace godot;

class KeybindsOverlay : public PanelContainer {
    GDCLASS(KeybindsOverlay, PanelContainer);

private:

protected:
    static void _bind_methods();

public:
    KeybindsOverlay();
    ~KeybindsOverlay();

    void _ready() override;
};
#endif
