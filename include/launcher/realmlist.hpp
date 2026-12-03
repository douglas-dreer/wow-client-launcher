#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace launcher {

struct RealmAddress
{
    std::string host;
    std::optional<std::uint16_t> port;
};

// Wraps a realmlist.wtf file, preserving comments and line endings.
class Realmlist
{
public:
    Realmlist() = default;
    explicit Realmlist(std::string content);

    static std::optional<Realmlist> fromFile(std::string const& path);

    std::optional<RealmAddress> address() const;
    void setAddress(RealmAddress const& address);

    std::string render() const;
    bool save(std::string const& path) const;

    std::vector<std::string> const& lines() const { return _lines; }

private:
    std::vector<std::string> _lines;
    std::string _eol = "\n";
    bool _trailingNewline = false;
};

// Parses "host[:port]" (IPv4 or hostname; port defaults to the auth port).
std::optional<RealmAddress> parseAddress(std::string_view text);

} // namespace launcher
