#include <iostream>
#include <string>

#include "launcher/realmlist.hpp"

namespace {

void usage(char const* program)
{
    std::cout << "Uso:\n"
              << "  " << program << " show <realmlist.wtf>\n"
              << "  " << program << " set  <realmlist.wtf> <host>[:<port>]\n";
}

} // namespace

int main(int argc, char** argv)
{
    if (argc < 3)
    {
        usage(argv[0]);
        return 1;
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
