#include <iostream>
#include <filesystem>
#include <map>
#include <string>
#include <cstdlib>
#include <cctype>
#include <chrono>

namespace fs = std::filesystem;

fs::path get_unique_path(const fs::path& target) {
    if (!fs::exists(target)) return target;
    std::string stem = target.stem().string();
    std::string ext = target.extension().string();
    fs::path parent = target.parent_path();
    int counter = 1;
    while (true) {
        fs::path candidate = parent / (stem + "_" + std::to_string(counter) + ext);
        if (!fs::exists(candidate)) return candidate;
        counter++;
    }
}

int main(int argc, char* argv[]) {
    fs::path target_dir;
    if (argc >= 2) {
        target_dir = argv[1];
    }
    else {
        const char* up = std::getenv("USERPROFILE");
        if (!up) {
            std::cerr << "[ERROR] USERPROFILE not found.\n";
            return 1;
        }
        target_dir = fs::path(up) / "Downloads";
    }

    if (!fs::exists(target_dir) || !fs::is_directory(target_dir)) {
        std::cerr << "[ERROR] Folder not found: " << target_dir << "\n";
        return 1;
    }

    auto start_time = std::chrono::steady_clock::now();

    std::cout << "=== File Sorter ===\n";
    std::cout << "Target folder: " << target_dir << "\n\n";

    std::map<std::string, std::string> ext_map = {
        {".pdf", "Documents"}, {".doc", "Documents"}, {".docx", "Documents"},
        {".xls", "Documents"}, {".xlsx", "Documents"}, {".txt", "Documents"},
        {".jpg", "Images"}, {".jpeg", "Images"}, {".png", "Images"},
        {".gif", "Images"}, {".webp", "Images"},
        {".zip", "Archives"}, {".rar", "Archives"}, {".7z", "Archives"},
        {".exe", "Installers"}, {".msi", "Installers"},
        {".mp4", "Video"}, {".mkv", "Video"}, {".avi", "Video"},
        {".mp3", "Audio"}, {".wav", "Audio"}, {".flac", "Audio"}
    };

    int moved = 0, renamed = 0, skipped = 0, errors = 0;

    for (const auto& entry : fs::directory_iterator(target_dir)) {
        try {
            if (!entry.is_regular_file()) continue;

            std::string ext = entry.path().extension().string();
            for (char& c : ext) c = std::tolower(static_cast<unsigned char>(c));

            auto it = ext_map.find(ext);
            if (it == ext_map.end()) { skipped++; continue; }

            fs::path dest_folder = target_dir / it->second;
            fs::create_directories(dest_folder);

            fs::path dest_path = dest_folder / entry.path().filename();
            bool was_renamed = false;

            if (fs::exists(dest_path)) {
                dest_path = get_unique_path(dest_path);
                was_renamed = true;
            }

            fs::rename(entry.path(), dest_path);
            moved++;
            if (was_renamed) {
                renamed++;
                std::cout << "[RENAMED] " << entry.path().filename()
                    << " -> " << dest_path.filename() << "\n";
            }
            else {
                std::cout << "[MOVED] " << entry.path().filename()
                    << " -> " << it->second << "/\n";
            }
        }
        catch (const std::exception& e) {
            std::cerr << "[ERROR] " << entry.path().filename()
                << ": " << e.what() << "\n";
            errors++;
        }
    }

    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now() - start_time).count();

    std::cout << "\n=== SUMMARY ===\n";
    std::cout << "Moved: " << moved << "\n";
    std::cout << "Renamed (name conflict): " << renamed << "\n";
    std::cout << "Skipped: " << skipped << "\n";
    std::cout << "Errors: " << errors << "\n";
    std::cout << "Time: " << ms << " ms\n";

    return 0;
}