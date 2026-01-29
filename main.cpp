#include <iostream>
#include <filesystem>
#include <map>
#include <string>

using namespace std;

namespace fs = filesystem;

int main() {
    string path = "./root_directory";
    map<string, string> extensions = {
        {".jpg", "Images"}, {".png", "Images"}, {".gif", "Images"}, {".jpeg", "Images"},
        {".pdf", "Documents"}, {".txt", "Documents"}, {".docx", "Documents"}, {".xlsx", "Documents"},
        {".cpp", "Source_Code"}, {".c", "Source_Code"}, {".py", "Source_Code"}, {".java", "Source_Code"},
        {".mp3", "Audio"}, {".wav", "Audio"},
        {".mp4", "Videos"}, {".mkv", "Videos"},
        {".zip", "Archives"}, {".rar", "Archives"}
    };

    try {
        for (const auto& entry : fs::directory_iterator(path)) {
            if (entry.is_regular_file()) {
                string ext = entry.path().extension().string();
                
                if (extensions.count(ext)) {
                    string targetDir = path + "/" + extensions[ext];
                    
                    fs::create_directory(targetDir);
                    
                    fs::rename(entry.path(), targetDir + "/" + entry.path().filename().string());
                    cout << "ARCHIVED: " << entry.path().filename() << " -> " << extensions[ext] << endl;
                }
            }
        }
    } catch (const exception& e) {
        cerr << "CRITICAL_ERROR: " << e.what() << endl;
    }

    return 0;
}