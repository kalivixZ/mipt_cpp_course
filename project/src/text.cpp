#include "text.h"

#include <cctype>
#include <algorithm>
namespace nano_edr {
std::string NormalizeLine(const std::string& initial_line) {
    std::string line_tolower;
    for (std::size_t i = 0; i < initial_line.size(); ++i) {
        char curr_char = initial_line[i];
        line_tolower += static_cast<char>(std::tolower(static_cast<unsigned char>(curr_char)));
    }
    return line_tolower;
}

bool LineEqual(const std::string& a, const std::string& b) {
    if (a.size() != b.size()) {
        return false;
    }
    return std::ranges::equal(a,b,[](auto&x,auto&y){
        return std::tolower(static_cast<unsigned char>(x)) == std::tolower(static_cast<unsigned char>(y));
    });
}

bool LineContains(const std::string& a, const std::string& b) {
    if (b.empty()){
        return true;
    }
    return !std::ranges::search(a,b,[](const auto&x, const auto& y){
        return std::tolower(static_cast<unsigned char>(x)) == std::tolower(static_cast<unsigned char>(y));}).empty();
}

bool LineEndsWith(const std::string& a, const std::string& b) {
    if (b.size()>a.size()){
        return false;
    }
    return std::ranges::equal(a.rbegin(),a.rbegin() + b.size(),b.rbegin(),b.rend(),[](const auto& x,const auto& y){
        return std::tolower(static_cast<unsigned char>(x)) == std::tolower(static_cast<unsigned char>(y));
    });
}
}  // namespace nano_edr
