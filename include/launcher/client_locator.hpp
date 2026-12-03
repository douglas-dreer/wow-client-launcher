#pragma once

#include <optional>
#include <string>
#include <vector>

namespace launcher {

struct ClientInstall
{
    std::string root;       // diretório raiz do cliente
    std::string locale;     // enUS, enGB, ptBR...
    std::string executable; // caminho do executável
};

struct LocateOptions
{
    std::vector<std::string> extraRoots;
    std::optional<std::string> preferredLocale;
};

// Localiza instalações do cliente 3.3.5a em Windows, macOS e Linux (Wine).
class ClientLocator
{
public:
    static std::vector<std::string> defaultRoots();
    static std::vector<ClientInstall> scan(LocateOptions const& options = {});
    static std::vector<std::string> localesIn(std::string const& root);
};

} // namespace launcher
