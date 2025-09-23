#include <iostream>

#include <dploader.hpp>
#include <hashlib/hl_md5.h>

// test code

int main() {
    load_datapack("/Users/Shared/25w35a");
    Registry<DensityFunction>::get().print_keys(std::cout, "DensityFunction");
    return 0;
}