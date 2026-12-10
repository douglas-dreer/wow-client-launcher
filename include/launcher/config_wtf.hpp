#pragma once

#include <optional>
#include <string>

namespace launcher {

// Leitura/escrita do config.wtf (gxWindow, gxResolution, portal, realmlist...).
class ConfigWtf
{
public:
    static std::optional<ConfigWtf> fromFile(std::string const& path);

    std::optional<std::string> get(std::string const& key) const;
    void set(std::string const& key, std::string const& value);
    bool save(std::string const& path) const;
    std::string render() const;

private:
    std::string _content;
};

} // namespace launcher
