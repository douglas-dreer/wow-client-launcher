#include <cstdlib>
#include <iostream>

#include "launcher/config_wtf.hpp"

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
    launcher::ConfigWtf config;
    config.set("gxWindow", "1");
    config.set("gxResolution", "1920x1080");
    CHECK(config.get("gxWindow") == "1");
    CHECK(config.get("gxResolution") == "1920x1080");

    config.set("gxWindow", "0");
    CHECK(config.get("gxWindow") == "0");
    CHECK(!config.get("inexistente"));

    std::cout << "OK\n";
    return EXIT_SUCCESS;
}
