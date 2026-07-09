/**
 * @file tokenize.hpp
 * @brief
 * @author Takashi Michikawa <tmichi@me.com>
 * @copyright (c) 2020  Takashi Michikawa
 * Released under the MIT license
 * https://opensource.org/licenses/mit-license.php
 */

#ifndef MI_TOKENIZE_HPP
#define MI_TOKENIZE_HPP 1

#include <string>
namespace mi {
        template<typename OutputIterator>
        inline void tokenize(std::string buf, OutputIterator result, const std::string& delimiter = std::string(" ")) {
                for (std::string::size_type end = 0; end != std::string::npos; buf = buf.substr(end + 1)) {
                        if (end = buf.find_first_of(delimiter) ; end > 0 && buf.length() > 0 ) {
                                *result++ = buf.substr(0, end);
                        }
                }
        }
}
#endif //MI_TOKENIZE_HPP
