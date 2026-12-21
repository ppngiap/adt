// test_harness.hpp - a minimal test harness shared by every C++ ADT.
//
// No third-party framework. A test is a function written with TEST(name);
// main() runs each one with RUN_TEST(name) and ends with
// `return TEST_SUMMARY();`.
//
//   ASSERT_TRUE(cond)            cond is true
//   ASSERT_FALSE(cond)           cond is false
//   ASSERT_EQ(expected, actual)  expected == actual (integers of different
//                                signedness compare by value, without a
//                                -Wsign-compare warning)
//   ASSERT_THROWS(expr, type)    evaluating expr throws an exception of
//                                `type` (or a class derived from it)
//
// A failed assertion prints where and why, then returns from the test, so
// the other tests still run. An exception that escapes a test (such as the
// stub's std::logic_error("not implemented")) fails that test only.
// TEST_SUMMARY() prints the totals and evaluates to 0 if every test passed,
// 1 otherwise, so the test program's exit status reports the result.
#ifndef ADT_TEST_HARNESS_HPP
#define ADT_TEST_HARNESS_HPP

#include <exception>
#include <iostream>
#include <optional>
#include <sstream>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

namespace th {

inline int tests_run = 0;
inline int tests_failed = 0;
inline bool current_failed = false;

inline void fail(const char *file, int line, const std::string &message)
{
    std::cout << "    " << file << ":" << line << ": " << message << '\n';
    current_failed = true;
}

// ---- printing values in failure messages --------------------------------

template <typename T, typename = void>
struct is_printable : std::false_type {};

template <typename T>
struct is_printable<T, std::void_t<decltype(std::declval<std::ostream &>()
                                            << std::declval<const T &>())>>
    : std::true_type {};

template <typename T>
std::string show(const T &value);

template <typename T>
std::string show(const std::vector<T> &values)
{
    std::string out = "{";
    for (std::size_t i = 0; i < values.size(); ++i) {
        out += (i == 0 ? "" : ", ") + show(values[i]);
    }
    return out + "}";
}

template <typename T>
std::string show(const std::optional<T> &value)
{
    return value ? show(*value) : std::string("nullopt");
}

inline std::string show(const std::string &value)
{
    return '"' + value + '"';
}

inline std::string show(bool value)
{
    return value ? "true" : "false";
}

template <typename T>
std::string show(const T &value)
{
    if constexpr (is_printable<T>::value) {
        std::ostringstream out;
        out << value;
        return out.str();
    } else {
        return "(unprintable value)";
    }
}

// ---- comparing values ---------------------------------------------------

template <typename A, typename B>
bool equal(const A &a, const B &b)
{
    if constexpr (std::is_integral_v<A> && std::is_integral_v<B> &&
                  !std::is_same_v<A, bool> && !std::is_same_v<B, bool> &&
                  std::is_signed_v<A> != std::is_signed_v<B>) {
        if constexpr (std::is_signed_v<A>) {
            return a >= 0 && static_cast<std::make_unsigned_t<A>>(a) == b;
        } else {
            return b >= 0 && a == static_cast<std::make_unsigned_t<B>>(b);
        }
    } else {
        return a == b;
    }
}

inline int summary()
{
    std::cout << '\n'
              << tests_run << " test(s), " << (tests_run - tests_failed)
              << " passed, " << tests_failed << " failed\n";
    return tests_failed == 0 ? 0 : 1;
}

} // namespace th

#define TEST(name) static void name()

#define ASSERT_TRUE(cond)                                                     \
    do {                                                                      \
        if (!(cond)) {                                                        \
            th::fail(__FILE__, __LINE__, "expected true: " #cond);            \
            return;                                                           \
        }                                                                     \
    } while (0)

#define ASSERT_FALSE(cond)                                                    \
    do {                                                                      \
        if (cond) {                                                           \
            th::fail(__FILE__, __LINE__, "expected false: " #cond);           \
            return;                                                           \
        }                                                                     \
    } while (0)

#define ASSERT_EQ(expected, actual)                                           \
    do {                                                                      \
        const auto &th_expected = (expected);                                 \
        const auto &th_actual = (actual);                                     \
        if (!th::equal(th_expected, th_actual)) {                             \
            th::fail(__FILE__, __LINE__,                                      \
                     "expected " + th::show(th_expected) + ", got " +         \
                         th::show(th_actual) + ": " #actual);                 \
            return;                                                           \
        }                                                                     \
    } while (0)

#define ASSERT_THROWS(expr, exception_type)                                   \
    do {                                                                      \
        std::string th_got = "no exception";                                  \
        bool th_caught = false;                                               \
        try {                                                                 \
            (void)(expr);                                                     \
        } catch (const exception_type &) {                                    \
            th_caught = true;                                                 \
        } catch (const std::exception &th_e) {                                \
            th_got = std::string("exception: ") + th_e.what();                \
        } catch (...) {                                                       \
            th_got = "an unknown exception";                                  \
        }                                                                     \
        if (!th_caught) {                                                     \
            th::fail(__FILE__, __LINE__,                                      \
                     "expected " #exception_type " from " #expr ", got " +    \
                         th_got);                                             \
            return;                                                           \
        }                                                                     \
    } while (0)

#define RUN_TEST(name)                                                        \
    do {                                                                      \
        th::current_failed = false;                                           \
        std::cout << "[ RUN  ] " #name << std::endl;                          \
        try {                                                                 \
            name();                                                           \
        } catch (const std::exception &th_e) {                                \
            th::fail(__FILE__, __LINE__,                                      \
                     std::string("unexpected exception: ") + th_e.what());    \
        } catch (...) {                                                       \
            th::fail(__FILE__, __LINE__, "unexpected unknown exception");     \
        }                                                                     \
        ++th::tests_run;                                                      \
        if (th::current_failed) {                                             \
            ++th::tests_failed;                                               \
            std::cout << "[ FAIL ] " #name << std::endl;                      \
        } else {                                                              \
            std::cout << "[  OK  ] " #name << std::endl;                      \
        }                                                                     \
    } while (0)

#define TEST_SUMMARY() th::summary()

#endif // ADT_TEST_HARNESS_HPP
