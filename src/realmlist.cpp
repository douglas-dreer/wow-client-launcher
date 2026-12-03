#include "launcher/realmlist.hpp"

#include <cctype>
#include <fstream>
#include <sstream>

namespace launcher {

namespace {

std::string trim(std::string_view view)
{
    auto begin = view.begin();
    auto end = view.end();
    while (begin != end && std::isspace(static_cast<unsigned char>(*begin)))
        ++begin;
    while (end != begin && std::isspace(static_cast<unsigned char>(*(end - 1))))
        --end;
    return std::string(begin, end);
}

bool startsWithCI(std::string_view text, std::string_view prefix)
{
    if (text.size() < prefix.size())
        return false;
    for (std::size_t i = 0; i < prefix.size(); ++i)
    {
        if (std::tolower(static_cast<unsigned char>(text[i])) !=
            std::tolower(static_cast<unsigned char>(prefix[i])))
            return false;
    }
    return true;
}

} // namespace

std::optional<RealmAddress> parseAddress(std::string_view text)
{
    std::string value = trim(text);
    if (value.empty())
        return std::nullopt;

    RealmAddress address;
    auto const colon = value.rfind(':');
    if (colon != std::string::npos)
    {
        address.host = value.substr(0, colon);
        try
        {
            auto const port = std::stoul(value.substr(colon + 1));
            if (port == 0 || port > 65535)
                return std::nullopt;
            address.port = static_cast<std::uint16_t>(port);
        }
        catch (...)
        {
            return std::nullopt;
        }
    }
    else
    {
        address.host = value;
    }

    if (address.host.empty())
        return std::nullopt;
    return address;
}

Realmlist::Realmlist(std::string content)
{
    if (content.find("\r\n") != std::string::npos)
        _eol = "\r\n";

    std::istringstream stream(content);
    std::string line;
    while (std::getline(stream, line))
    {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        _lines.push_back(line);
    }
    // Preserva um newline final caso o arquivo termine com quebra de linha.
    if (!content.empty() && (content.back() == '\n' || content.back() == '\r'))
        _trailingNewline = true;
}

std::optional<Realmlist> Realmlist::fromFile(std::string const& path)
{
    std::ifstream file(path, std::ios::binary);
    if (!file)
        return std::nullopt;
    std::ostringstream buffer;
    buffer << file.rdbuf();
    return Realmlist(buffer.str());
}

std::optional<RealmAddress> Realmlist::address() const
{
    for (auto const& line : _lines)
    {
        std::string value = trim(line);
        if (startsWithCI(value, "set realmlist"))
            return parseAddress(value.substr(std::string("set realmlist").size()));
    }
    return std::nullopt;
}

void Realmlist::setAddress(RealmAddress const& address)
{
    std::string value = "set realmlist " + address.host;
    if (address.port)
        value += ":" + std::to_string(*address.port);

    for (auto& line : _lines)
    {
        if (startsWithCI(trim(line), "set realmlist"))
        {
            line = value;
            return;
        }
    }
    _lines.push_back(value);
}

std::string Realmlist::render() const
{
    std::string out;
    for (std::size_t i = 0; i < _lines.size(); ++i)
    {
        out += _lines[i];
        if (i + 1 < _lines.size() || _trailingNewline)
            out += _eol;
    }
    return out;
}

bool Realmlist::save(std::string const& path) const
{
    std::ofstream file(path, std::ios::binary | std::ios::trunc);
    if (!file)
        return false;
    file << render();
    return static_cast<bool>(file);
}

} // namespace launcher
