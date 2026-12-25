#pragma once

#include "tui/terminal.hpp"

#include <string>

namespace bible::tui {

enum class FontBackend {
    None,           // Basic headless TTY / SSH without bridge (VT100 DECDHL 2x fallback)
    MacTerminal,    // Local macOS Terminal.app via AppleScript (real font pt size 8..48)
    RemoteBridge,   // Remote SSH session connected to macOS Terminal.app font bridge (real pt size 8..48)
    KittyOsc66,     // Kitty / Ghostty Text Sizing Protocol (OSC 66)
    XtermOsc50      // xterm relative font size via OSC 50
};

struct TextScale {
    bool use_osc66 = false;
    bool use_decdhl = false;
    bool bold = false;
    int s = 1;       // OSC 66 integer scale (1..4)
    int n = 0;       // OSC 66 fractional numerator (0 = none)
    int d = 0;       // OSC 66 fractional denominator
    int cell_h = 1;  // screen rows consumed by one wrapped line
    int cell_w = 1;  // screen cols consumed per character (for word-wrap width)

    std::string osc66_meta() const;
};

class FontZoom {
public:
    static constexpr int kMinFontPt = 8;
    static constexpr int kMaxFontPt = 48;
    static constexpr int kDefaultFontPt = 12;
    static constexpr int kFontStepPt = 2;
    static constexpr int kMinZoomLevel = -4;
    static constexpr int kMaxZoomLevel = 18;
    static constexpr int kMaxOsc66Level = 6;
    static constexpr int kDefaultBridgePort = 47831;

    explicit FontZoom(const Terminal& term);

    // Probe active TTY (after Terminal::enter()) if no native/bridge backend was detected.
    void probe_terminal();

    FontBackend backend() const noexcept { return backend_; }
    bool supports_native_font() const noexcept {
        return backend_ == FontBackend::MacTerminal ||
               backend_ == FontBackend::RemoteBridge ||
               backend_ == FontBackend::XtermOsc50;
    }

    TextScale text_scale() const noexcept;

    int font_size() const noexcept { return font_size_; }
    int zoom_level() const noexcept { return zoom_level_; }

    // Apply previously saved state at startup.
    void restore(int saved_font_size, int saved_zoom_level);

    // Sync current font size from native terminal (local macOS Terminal.app) before saving.
    void sync_from_terminal();

    // Adjust font size (+1 = increase, -1 = decrease). Returns human-readable short status label.
    std::string step(int direction);

    // Reset to default font size / zoom level.
    std::string reset();

    // Short label for status bar (empty when at default).
    std::string status_label() const;

    const std::string& last_error() const noexcept { return last_error_; }

private:
    FontBackend detect_backend() noexcept;
    bool probe_osc66_support() const;
    int query_native_font_size() const;
    bool apply_native_font_size(int pt);
    void apply_xterm_delta(int delta_steps) const;

    const Terminal& term_;
    FontBackend backend_ = FontBackend::None;
    std::string tty_path_;
    int bridge_port_ = kDefaultBridgePort;
    int initial_font_size_ = kDefaultFontPt;
    int font_size_ = 0;   // 0 = unchanged / default
    int zoom_level_ = 0;  // relative zoom steps
    std::string last_error_;
};

} // namespace bible::tui
