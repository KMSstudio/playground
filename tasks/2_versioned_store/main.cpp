// main.cpp

#include <iostream>
#include "VersionedStore.hpp"

int main(void) {
    VersionedStore vs;
    vs.set("a", "hello");
    vs.set("b", "world");
    vs.set("a", "foo");
    std::cout << "get(\"a\") " << vs.get("a").value_or("nullopt") << '\n';
    std::cout << "getAt(\"a\", 2) " << vs.getAt("a", 2).value_or("nullopt") << '\n';
    std::cout << "erase(\"a\") " << vs.erase("a") << '\n';
    std::cout << "get(\"a\") " << vs.get("a").value_or("nullopt") << '\n';
    std::cout << "getAt(\"a\", 3) " << vs.getAt("a", 3).value_or("nullopt") << '\n';
    vs.set("a", "bar");
    std::cout << "getAt(\"a\", 4) " << vs.getAt("a", 4).value_or("nullopt") << '\n';
    std::cout << "get(\"a\") " << vs.get("a").value_or("nullopt") << '\n';
    return 0;
}
