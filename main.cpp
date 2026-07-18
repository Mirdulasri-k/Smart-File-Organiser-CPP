#include <iostream>
#include <filesystem>
#include <unordered_map>

namespace fs = std::filesystem;

void moveFile(const fs::directory_entry &item,
              const fs::path &folder,
              const std::string &name)
{
    fs::path destination = folder / name;
    int count = 1;
    if (!fs::exists(destination))
    {
        fs::create_directory(destination);
    }
    fs::path target = destination / item.path().filename();

    while (fs::exists(target))
    {
        std::string newName =
            item.path().stem().string() +
            "(" +
            std::to_string(count) +
            ")" +
            item.path().extension().string();
    
        target = destination / newName;

        count++;
    }


    fs::rename(item.path(), target);
}

int main()
{
    std::cout << "====================\n";
    std::cout << "Smart File Organiser\n";
    std::cout << "====================\n";

    fs::path folder;
    std::cout << "Enter the folder path: ";
    std::cin >> folder;

    if (!fs::exists(folder))
    {
        std::cout << "Folder does not exist\n";
        return 0;
    }

    if (!fs::is_directory(folder))
    {
        std::cout << "The given path is not a directory\n";
        return 0;
    }

    std::cout << "Path and folder exists\n";

    std::unordered_map<std::string, std::string> fileTypes =
    {
        {".pdf", "Documents"},
        {".doc", "Documents"},
        {".docx", "Documents"},
        {".txt", "Documents"},

        {".jpg", "Images"},
        {".jpeg", "Images"},
        {".png", "Images"},

        {".mp3", "Music"},
        {".wav", "Music"},

        {".mp4", "Videos"},
        {".avi", "Videos"},
        {".mkv", "Videos"}
    };
    int documentCount = 0;
    int imageCount = 0;
    int musicCount = 0;
    int videoCount = 0;
    int otherCount = 0;

    for (const auto &item : fs::directory_iterator(folder))
    {
        if (fs::is_directory(item))
        {
            continue;
        }

        std::string extension = item.path().extension().string();

        auto it = fileTypes.find(extension);

        if (it != fileTypes.end())
        {
            std::cout << item.path().filename()
                      << " -> "
                      << it->second
                      << "\n";

            moveFile(item, folder, it->second);

            if (it->second == "Documents")
                documentCount++;
            else if (it->second == "Images")
                imageCount++;
            else if (it->second == "Music")
                musicCount++;
            else if (it->second == "Videos")
                videoCount++;
        
        }
        else
        {
            std::cout << item.path().filename()
                      << " -> Others\n";

            moveFile(item, folder, "Others");
            otherCount++;
        }
    }
    std::cout << "\n====================\n";
    std::cout << "Summary\n";
    std::cout << "====================\n";
    std::cout << "Documents : " << documentCount << "\n";
    std::cout << "Images    : " << imageCount << "\n";
    std::cout << "Music     : " << musicCount << "\n";
    std::cout << "Videos    : " << videoCount << "\n";
    std::cout << "Others    : " << otherCount << "\n";

    return 0;
}