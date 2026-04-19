#include "sort.hpp"
#include <algorithm>
#include <iostream>
#include <random>
#include <thread>
#include <vector>
using namespace std::chrono_literals;
class value;
extern std::vector<value> vec;
bool show_proc = false;
std::string last_printed;
class value {
  public:
    int id;
    static void print_vec() {
        if (!show_proc) return;
        std::cout << "\033[H\033[2J";
        int max = 0;
        for (const auto &i : vec) {
            max = std::max(max, i.id);
        }
        constexpr char green[] = "\033[42m";
        constexpr char none[] = "\033[0m";
        bool is_none = true;
        std::string out;
        while (max) {
            for (const auto &i : vec) {
                if (i.id >= max) {
                    if (is_none)
                        out += green;
                    is_none = false;
                } else {
                    if (!is_none)
                        out += none;
                    is_none = true;
                }
                out += "    ";
            }
            out += none;
            is_none = true;
            out += "\n";
            max--;
        }
        if (out != last_printed) {
            std::cout << out << std::endl;
            std::this_thread::sleep_for(5ms);
        }
        last_printed = out;
    }
    value() : id(-1) {
    }
    explicit value(int id) : id(id) {}

    value(const value &other) : id(other.id) {
        print_vec();
    }

    value(value &&other) noexcept : id(other.id) {
        print_vec();
    }

    value &operator=(const value &other) {
        id = other.id;
        print_vec();
        return *this;
    }

    value &operator=(value &&other) noexcept {
        id = other.id;
        print_vec();
        return *this;
    }

    bool operator<(const value &other) const { return id < other.id; }
    bool operator>(const value &other) const { return id > other.id; }
    bool operator<=(const value &other) const { return id <= other.id; }
    bool operator>=(const value &other) const { return id >= other.id; }
};
std::vector<value> vec;
void gen_vec(size_t n) {
    vec.clear();
    vec.reserve(n);
    for (int i = 1; i <= static_cast<int>(n); ++i) {
        vec.emplace_back(i);
    }
    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(vec.begin(), vec.end(), g);
}
int main() {
    gen_vec(100);
    show_proc = true;
    // bubble_sort(vec);
    // insertion_sort(vec);
    // std::sort(vec.begin(),vec.end());
    // heap_sort(vec);
    // quick_sort(vec);
    // merge_sort(vec);
    // gnome_sort(vec);
    // comb_sort(vec);
    // shell_sort(vec);
    return 0;
}
