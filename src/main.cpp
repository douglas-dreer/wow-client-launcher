#include <iostream>
#include <string>

#include "launcher/client_locator.hpp"
#include "launcher/version.hpp"
#include "launcher/realmlist.hpp"

namespace {

void usage(char const* program)
{
    std::cout << "Uso:\n"
              << "  " << program << " show <realmlist.wtf>\n"
              << "  " << program << " set  <realmlist.wtf> <host>[:<port>]\n"
              << "  " << program << " locate [client-root...]\n";
}

} // namespace

int main(int argc, char** argv)
{
    if (argc == 2 && std::string(argv[1]) == "--version")
    {
        std::cout << "wow-client-launcher " << WOW_CLIENT_LAUNCHER_VERSION << "\n";
        return 0;
    }

    if (argc < 2)
    {
        usage(argv[0]);
        return 1;
    }

    if (std::string(argv[1]) == "locate")
    {
        launcher::LocateOptions options;
        for (int i = 2; i < argc; ++i)
            options.extraRoots.emplace_back(argv[i]);

        auto const installs = launcher::ClientLocator::scan(options);
        if (installs.empty())
        {
            std::cout << "Nenhuma instalacao do cliente encontrada.\n";
            return 0;
        }
        for (auto const& install : installs)
            std::cout << install.locale << "  " << install.executable << "\n";
        return 0;
    }

    std::string const command = argv[1];
    std::string const path = argv[2];

    auto realmlist = launcher::Realmlist::fromFile(path);
    if (!realmlist)
    {
        std::cerr << "Nao foi possivel abrir: " << path << "\n";
        return 2;
    }

    if (command == "show")
    {
        if (auto const address = realmlist->address())
            std::cout << address->host << (address->port ? ":" + std::to_string(*address->port) : "") << "\n";
        else
            std::cout << "(sem entrada realmlist)\n";
        return 0;
    }

    if (command == "set" && argc >= 4)
    {
        auto const address = launcher::parseAddress(argv[3]);
        if (!address)
        {
            std::cerr << "Endereco invalido: " << argv[3] << "\n";
            return 3;
        }
        realmlist->setAddress(*address);
        if (!realmlist->save(path))
        {
            std::cerr << "Nao foi possivel salvar: " << path << "\n";
            return 4;
        }
        std::cout << "realmlist atualizado para " << address->host << "\n";
        return 0;
    }

    usage(argv[0]);
    return 1;
}
