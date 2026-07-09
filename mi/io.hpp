#ifndef MI_IO_HPP
#define MI_IO_HPP 1
#include <fstream>
#include <tuple>
template <typename... Args>
std::istream& operator>>(std::istream& is, std::tuple<Args...>& t);

namespace mi {
        /**
         * @brief Read binary data from a stream (tuple version).
         * @tparam Args Types of the data.
         * @param in input stream.
         * @return Tuple of the data.
         */
        template <typename... Args>
        inline std::tuple<Args...> fread(std::istream& in) {
                std::tuple<Args...> result;
                std::apply(
                        [&in](Args&... v) {
                                (in.read(reinterpret_cast<char*>(&v), sizeof(v)), ...);
                        },
                        result);
                return result;
        }

        /**
         * @brief Write binary data to a stream (tuple version).
         * @param out  output stream.
         * @retval true  Success.
         * @retval false Failure.
         */

        inline bool fwrite(std::ostream& out) { return out.good(); }

        template <typename Head, typename... Tail>
        inline bool fwrite(std::ostream& out, Head&& head, Tail&&... tail) {
                return out.write(reinterpret_cast<char*>(&head), sizeof(Head)).good() &&
                        mi::fwrite(out, std::forward<Tail>(tail)...);
        }

        /**
         * @brief
         * @tparam I
         * @tparam Args
         * @return
         */
        template <std::size_t I = 0, typename... Args>
        typename std::enable_if<I == sizeof...(Args), void>::type
        read_tuple(std::istream&, std::tuple<Args...>&) {
        }

        /**
         * @brief
         * @tparam I
         * @tparam Args
         * @param is
         * @param t
         * @return
         */
        template <std::size_t I = 0, typename... Args>
        typename std::enable_if<
                I < sizeof...(Args), void>::type read_tuple(std::istream& is,
                                                            std::tuple<Args...>& t) {
                is >> std::get<I>(t);
                read_tuple<I + 1>(is, t);
        }
} // namespace mi

template <typename... Args>
std::istream& operator>>(std::istream& is, std::tuple<Args...>& t) {
        mi::read_tuple(is, t);
        return is;
}
#endif // MI_IO_HPP
