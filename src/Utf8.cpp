#include "Utf8.h"

#include <cstdint>
#include <stdexcept>

namespace Utf8 {

    std::u32string decode(std::string_view text) {
        std::u32string result;

        std::size_t i = 0;

        while (i < text.size()) {
            const auto firstByte =
                static_cast<unsigned char>(text[i]);

            char32_t codePoint = 0;
            std::size_t length = 0;

            if (firstByte <= 0x7F) {
                codePoint = firstByte;
                length = 1;
            } else if (firstByte >= 0xC2 &&
                       firstByte <= 0xDF) {
                codePoint = firstByte & 0x1F;
                length = 2;
            } else if (firstByte >= 0xE0 &&
                       firstByte <= 0xEF) {
                codePoint = firstByte & 0x0F;
                length = 3;
            } else if (firstByte >= 0xF0 &&
                       firstByte <= 0xF4) {
                codePoint = firstByte & 0x07;
                length = 4;
            } else {
                throw std::runtime_error("Invalid UTF-8 leading byte.");
            }

            if (i + length > text.size()) {
                throw std::runtime_error("Incomplete UTF-8 sequence.");
            }

            for (std::size_t j = 1; j < length; ++j) {
                const auto nextByte =
                    static_cast<unsigned char>(text[i + j]);

                if ((nextByte & 0xC0) != 0x80) {
                    throw std::runtime_error(
                        "Invalid UTF-8 continuation byte."
                    );
                }

                if (j == 1) {
                    if (firstByte == 0xE0 && nextByte < 0xA0) {
                        throw std::runtime_error("Overlong UTF-8 sequence.");
                    }

                    if (firstByte == 0xED && nextByte > 0x9F) {
                        throw std::runtime_error("UTF-8 surrogate detected.");
                    }

                    if (firstByte == 0xF0 && nextByte < 0x90) {
                        throw std::runtime_error("Overlong UTF-8 sequence.");
                    }

                    if (firstByte == 0xF4 && nextByte > 0x8F) {
                        throw std::runtime_error("Invalid Unicode code point.");
                    }
                }

                codePoint = (codePoint << 6) | (nextByte & 0x3F);
            }

            result.push_back(codePoint);
            i += length;
        }

        return result;
    }


    std::string encode(std::u32string_view text) {
        std::string result;

        for (char32_t codePoint : text) {

            if (codePoint <= 0x7F) {
                result.push_back(
                    static_cast<char>(codePoint)
                );
            }
            else if (codePoint <= 0x7FF) {
                result.push_back(
                    static_cast<char>(0xC0 | (codePoint >> 6))
                );

                result.push_back(
                    static_cast<char>(0x80 | (codePoint & 0x3F))
                );
            }
            else if (codePoint >= 0xD800 &&
                     codePoint <= 0xDFFF) {
                throw std::runtime_error("Invalid Unicode surrogate.");
                     }
            else if (codePoint <= 0xFFFF) {
                result.push_back(
                    static_cast<char>(0xE0 | (codePoint >> 12))
                );

                result.push_back(
                    static_cast<char>(
                        0x80 | ((codePoint >> 6) & 0x3F)
                    )
                );

                result.push_back(
                    static_cast<char>(0x80 | (codePoint & 0x3F))
                );
            }
            else if (codePoint <= 0x10FFFF) {
                result.push_back(
                    static_cast<char>(0xF0 | (codePoint >> 18))
                );

                result.push_back(
                    static_cast<char>(
                        0x80 | ((codePoint >> 12) & 0x3F)
                    )
                );

                result.push_back(
                    static_cast<char>(
                        0x80 | ((codePoint >> 6) & 0x3F)
                    )
                );

                result.push_back(
                    static_cast<char>(0x80 | (codePoint & 0x3F))
                );
            }
            else {
                throw std::runtime_error("Invalid Unicode code point.");
            }
        }

        return result;
    }
}
