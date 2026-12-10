#include "launcher/config_wtf.hpp"

#include <fstream>
#include <sstream>

namespace launcher {

namespace {

std::string escape(std::string const& value)
{
    std::string out;
    out.reserve(value.size() + 2);
    out.push_back('"');
    for (char c : value)
    {
        if (c == '"' || c == '\\')
            out.push_back('\\');
        out.push_back(c);
    }
    out.push_back('"');
    return out;
}

} // namespace

std::optional<ConfigWtf> ConfigWtf::fromFile(std::string const& path)
{
    std::ifstream file(path, std::ios::binary);
    if (!file)
        return std::nullopt;
    std::ostringstream buffer;
    buffer << file.rdbuf();
    ConfigWtf config;
    config._content = buffer.str();
    return config;
}

std::optional<std::string> ConfigWtf::get(std::string const& key) const
{
    std::istringstream stream(_content);
    std::string line;
    while (std::getline(stream, line))
    {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        auto const space = line.find(' ');
        if (space == std::string::npos || line.substr(0, space) != key)
            continue;
        std::string value = line.substr(space + 1);
        if (value.size() >= 2 && value.front() == '"' && value.back() == '"')
            value = value.substr(1, value.size() - 2);
        return value;
    }
    return std::nullopt;
}

void ConfigWtf::set(std::string const& key, std::string const& value)
{
    std::istringstream stream(_content);
    std::ostringstream out;
    std::string line;
    bool replaced = false;
    while (std::getline(stream, line))
    {
        auto const space = line.find(' ');
        if (space != std::string::npos && line.substr(0, space) == key)
        {
            out << key << ' ' << escape(value) << '\n';
            replaced = true;
        }
        else
        {
            out << line << '\n';
        }
    }
    if (!replaced)
        out << key << ' ' << escape(value) << '\n';
    _content = out.str();
}

std::string ConfigWtf::render() const { return _content; }

bool ConfigWtf::save(std::string const& path) const
{
    std::ofstream file(path, std::ios::binary | std::ios::trunc);
    if (!file)
        return false;
    file << _content;
    return static_cast<bool>(file);
}

} // namespace launcher
