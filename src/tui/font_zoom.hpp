#pragma once

#include "tui/terminal.hpp"

#include <string>

namespace bible::tui {

enum class FontBackend {
    None,           // Headless TTY / SSH / tmux (layout zoom fallback)
    MacTerminal,    // macOS Terminal.app via AppleScript (real font pt size)
    Kitty,          // Kitty terminal via kitten remote control (real font pt size)
    XtermOsc50      // xterm relative font size via OSC 50
};

class FontZoom {
public:
    static constexpr int kMinFontPt = 8;
    static constexpr int kMaxFontPt = 48;
    static constexpr int kDefaultFontPt = 12;
    static constexpr int kFontStepPt = 2;
    static constexpr int kMinZoomLevel = -4;
    static constexpr int kMaxZoomLevel = 8;

    explicit FontZoom(const Terminal& term);

    FontBackend backend() const noexcept { return backend_; }
    bool supports_native_font() const noexcept { return backend_ != FontBackend::None; }

    // True when running in headless/SSH mode with VT100 DECDHL 2x double-size font enabled.
    bool is_double_size() const noexcept { return backend_ == FontBackend::None && zoom_level_ >= 1; }

    // True when bold text rendering is active in headless/SSH 2x+ mode.
    bool is_bold_text() const noexcept { return backend_ == FontBackend::None && zoom_level_ >= 2; }

    int font_size() const noexcept { return font_size_; }
    int zoom_level() const noexcept { return zoom_level_; }

    // Apply previously saved state at startup.
    void restore(int saved_font_size, int saved_zoom_level);

    // Sync current font size from native terminal (e.g., if user zoomed via Cmd++/Cmd+-) before saving.
    void sync_from_terminal();

    // Adjust font size (+1 = increase, -1 = decrease). Returns human-readable short status label.
    std::string step(int direction);

    // Reset to default font size / zoom level.
    std::string reset();

    // Short label for status bar (empty when at default).
    std::string status_label() const;

    const std::string& last_error() const noexcept { return last_error_; }

private:
    FontBackend detect_backend() const noexcept;
    int query_native_font_size() const;
    bool apply_native_font_size(int pt);
    void apply_xterm_delta(int delta_steps) const;

    const Terminal& term_;
    FontBackend backend_ = FontBackend::None;
    std::string tty_path_;
    int initial_font_size_ = kDefaultFontPt;
    int font_size_ = 0;   // 0 = unchanged / default
    int zoom_level_ = 0;  // relative zoom steps (-4..+8)
    std::string last_error_;
};

} // namespace bible::tui
