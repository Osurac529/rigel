#pragma once

#include <cstdint>
#include <variant>
#include <vector>

namespace rigel::argument_parser {

using ArgumentValue = std::variant<
    std::monostate,
    float,
    std::uint32_t,
    std::string,
    std::filesystem::path,
    std::vector<float>,
    std::vector<std::uint32_t>,
    std::vector<std::string>,
    std::vector<std::filesystem::path>>;

} // namespace rigel::argument_parser
