#include <cstdlib>
#include <iostream>

#include "launcher/realmlist.hpp"

#define CHECK(expr)                                                                  \
    do                                                                               \
    {                                                                                \
        if (!(expr))                                                                 \
        {                                                                            \
            std::cerr << "FALHOU: " #expr " em " << __FILE__ << ":" << __LINE__ << "\n"; \
            return EXIT_FAILURE;                                                     \
        }                                                                            \
    } while (false)

int main()
{
    launcher::Realmlist realmlist("set realmlist 127.0.0.1\n");
    CHECK(realmlist.address().has_value());
    CHECK(realmlist.address()->host == "127.0.0.1");
    CHECK(!realmlist.address()->port.has_value());

    realmlist.setAddress({"10.1.2.16", 3724});
    CHECK(realmlist.address()->host == "10.1.2.16");
    CHECK(realmlist.address()->port == 3724);
    CHECK(realmlist.render() == "set realmlist 10.1.2.16:3724\n");

    CHECK(!launcher::parseAddress(""));
    CHECK(!launcher::parseAddress("host:99999"));
    CHECK(launcher::parseAddress("wow.example.com:3724")->port == 3724);

    // CRLF e comentarios preservados.
    launcher::Realmlist crlf("# comentario\r\nset realmlist 127.0.0.1\r\n");
    CHECK(crlf.render().find("\r\n") != std::string::npos);
    CHECK(crlf.render().find("# comentario") == 0);
    CHECK(launcher::parseAddress(" 10.0.0.5 ") -> host == "10.0.0.5");

    std::cout << "OK\n";
    return EXIT_SUCCESS;
}
