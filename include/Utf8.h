#pragma once

#include <string>
#include <string_view>

namespace Utf8 {

    std::u32string decode(std::string_view text);

    std::string encode(std::u32string_view text);

}