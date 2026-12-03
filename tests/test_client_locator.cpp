#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>

#include "launcher/client_locator.hpp"

namespace fs = std::filesystem;

int main()
{
    fs::path const root = fs::temp_directory_path() / "wow_launcher_locator_test";
    fs::remove_all(root);
    fs::create_directories(root / "Data" / "enUS");
    fs::create_directories(root / "Data" / "ptBR");
    fs::create_directories(root / "Data" / "not-a-locale");
    std::ofstream(root / "Wow.exe") << "stub";
    std::ofstream(root / "Data" / "enUS" / "realmlist.wtf") << "set realmlist 127.0.0.1\n";
    std::ofstream(root / "Data" / "ptBR" / "realmlist.wtf") << "set realmlist 127.0.0.1\n";

    launcher::LocateOptions options;
    options.extraRoots.push_back(root.string());
    auto const installs = launcher::ClientLocator::scan(options);
    if (installs.size() != 2)
    {
        std::cerr << "esperava 2 installs, obteve " << installs.size() << "\n";
        return EXIT_FAILURE;
    }
    if (installs.front().locale != "enUS" || installs.back().locale != "ptBR")
    {
        std::cerr << "locales inesperados\n";
        return EXIT_FAILURE;
    }

    fs::remove_all(root);
    std::cout << "OK\n";
    return EXIT_SUCCESS;
}
