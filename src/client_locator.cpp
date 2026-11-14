#include "launcher/client_locator.hpp"

#include <algorithm>
#include <cstdlib>
#include <filesystem>

namespace fs = std::filesystem;

namespace launcher {

namespace {

std::optional<std::string> env(char const* name)
{
#if defined(_WIN32)
    char* value = nullptr;
    std::size_t length = 0;
    if (_dupenv_s(&value, &length, name) != 0 || value == nullptr)
        return std::nullopt;
    std::string result(value);
    std::free(value);
    return result;
#else
    char const* value = std::getenv(name);
    if (value == nullptr)
        return std::nullopt;
    return std::string(value);
#endif
}

void addCandidate(std::vector<std::string>& roots, std::optional<std::string> const& base, std::string const& sub)
{
    if (!base)
        return;
    fs::path candidate = fs::path(*base) / sub;
    if (fs::is_directory(candidate))
        roots.push_back(candidate.string());
}

} // namespace

std::vector<std::string> ClientLocator::defaultRoots()
{
    std::vector<std::string> roots;
#if defined(_WIN32)
    addCandidate(roots, env("PROGRAMFILES(X86)"), "World of Warcraft");
    addCandidate(roots, env("PROGRAMFILES"), "World of Warcraft");
#elif defined(__APPLE__)
    addCandidate(roots, std::string("/Applications"), "World of Warcraft");
    addCandidate(roots, std::string("/Applications"), "World of Warcraft.app/Contents/Resources");
#else
    if (auto const home = env("HOME"))
    {
        addCandidate(roots, home, ".wine/drive_c/Program Files (x86)/World of Warcraft");
        addCandidate(roots, home, ".wine/drive_c/Program Files/World of Warcraft");
        addCandidate(roots, home, "Games/world-of-warcraft");
    }
#endif
    return roots;
}

std::vector<std::string> ClientLocator::localesIn(std::string const& root)
{
    std::vector<std::string> locales;
    fs::path const data = fs::path(root) / "Data";
    std::error_code ec;
    if (!fs::is_directory(data, ec))
        return locales;

    for (auto const& entry : fs::directory_iterator(data, ec))
    {
        if (!entry.is_directory())
            continue;
        std::string name = entry.path().filename().string();
        if (name.size() == 4 && fs::is_regular_file(entry.path() / "realmlist.wtf", ec))
            locales.push_back(std::move(name));
    }
    std::sort(locales.begin(), locales.end());
    return locales;
}

std::vector<ClientInstall> ClientLocator::scan(LocateOptions const& options)
{
    std::vector<std::string> roots = defaultRoots();
    roots.insert(roots.end(), options.extraRoots.begin(), options.extraRoots.end());

    std::vector<ClientInstall> installs;
    for (auto const& root : roots)
    {
        std::error_code ec;
        if (!fs::is_directory(root, ec))
            continue;

        std::string executable;
        for (auto const& name : {"Wow.exe", "Wow.app", "Wow"})
        {
            if (fs::exists(fs::path(root) / name, ec))
            {
                executable = (fs::path(root) / name).string();
                break;
            }
        }
        if (executable.empty())
            continue;

        auto locales = localesIn(root);
        if (options.preferredLocale && std::find(locales.begin(), locales.end(), *options.preferredLocale) != locales.end())
            locales.insert(locales.begin(), *options.preferredLocale);

        for (auto const& locale : locales)
            installs.push_back({root, locale, executable});
    }
    return installs;
}

} // namespace launcher
