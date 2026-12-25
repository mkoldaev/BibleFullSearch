#include "state/app_state.hpp"
#include "data/bible_data.hpp"

#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>

namespace bible {

namespace fs = std::filesystem;

std::string default_state_file_path() {
    if (const char* override_path = std::getenv("BIBLE_SEARCH_STATE_FILE");
        override_path && override_path[0] != '\0') {
        return std::string(override_path);
    }
    std::string lang = get_bible().lang_code ? get_bible().lang_code : "ru";
    std::string filename = (lang == "ru") ? "state.conf" : ("state_" + lang + ".conf");
    if (const char* xdg_state = std::getenv("XDG_STATE_HOME");
        xdg_state && xdg_state[0] != '\0') {
        return (fs::path(xdg_state) / "biblefullsearch" / filename).string();
    }
    if (const char* home = std::getenv("HOME"); home && home[0] != '\0') {
        return (fs::path(home) / ".config" / "biblefullsearch" / filename).string();
    }
    return "." + filename;
}

ReadingState load_state(const BibleDataset& ds, const std::string& path) {
    ReadingState st;
    std::ifstream in(path);
    if (!in.is_open()) {
        return st;
    }

    std::string line;
    while (std::getline(in, line)) {
        auto eq = line.find('=');
        if (eq == std::string::npos) {
            continue;
        }
        std::string key = line.substr(0, eq);
        std::string val = line.substr(eq + 1);
        try {
            if (key == "book") {
                st.book = static_cast<uint16_t>(std::stoul(val));
            } else if (key == "chapter") {
                st.chapter = static_cast<uint16_t>(std::stoul(val));
            } else if (key == "top_verse") {
                st.top_verse = static_cast<uint16_t>(std::stoul(val));
            } else if (key == "verse_line_offset") {
                st.verse_line_offset = static_cast<uint16_t>(std::stoul(val));
            } else if (key == "scroll_line") {
                st.scroll_line = static_cast<uint32_t>(std::stoul(val));
            } else if (key == "font_size") {
                int fs_val = std::stoi(val);
                if (fs_val == 0 || (fs_val >= 8 && fs_val <= 48)) {
                    st.font_size = fs_val;
                }
            } else if (key == "zoom_level") {
                int zl = std::stoi(val);
#ifdef BIBLE_PLATFORM_LINUX
                if (zl >= -4 && zl <= 18) {
#else
                if (zl >= -4 && zl <= 8) {
#endif
                    st.zoom_level = zl;
                }
            }
        } catch (...) {
            // Ignore malformed lines
        }
    }

    // Clamp to valid dataset ranges
    if (st.book < 1 || st.book > ds.book_count) {
        st.book = 1;
        st.chapter = 1;
        st.top_verse = 1;
        st.verse_line_offset = 0;
        st.scroll_line = 0;
        return st;
    }
    const auto& b = ds.book(st.book);
    if (st.chapter < 1 || st.chapter > b.chapter_count) {
        st.chapter = 1;
        st.top_verse = 1;
        st.verse_line_offset = 0;
        st.scroll_line = 0;
    }
    return st;
}

bool save_state(const ReadingState& state, const std::string& path) {
    try {
        fs::path target(path);
        if (target.has_parent_path()) {
            fs::create_directories(target.parent_path());
        }
        fs::path tmp = target;
        tmp += ".tmp";

        {
            std::ofstream out(tmp, std::ios::out | std::ios::trunc);
            if (!out.is_open()) {
                return false;
            }
            out << "book=" << state.book << "\n";
            out << "chapter=" << state.chapter << "\n";
            out << "top_verse=" << state.top_verse << "\n";
            out << "verse_line_offset=" << state.verse_line_offset << "\n";
            out << "scroll_line=" << state.scroll_line << "\n";
            out << "font_size=" << state.font_size << "\n";
            out << "zoom_level=" << state.zoom_level << "\n";
            out.flush();
            if (!out.good()) {
                return false;
            }
        }
        fs::rename(tmp, target);
        return true;
    } catch (...) {
        return false;
    }
}

} // namespace bible
