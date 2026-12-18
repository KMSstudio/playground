// main.cpp

#include <iostream>
#include <cassert>
#include <cstddef>
#include <cstdlib>
#include <new>
#include <functional>
#include "VersionedStore.hpp"

template<typename M, typename... Args>
void assertVSThrow(VersionedStore& vs, M&& method, Args&&... args) {
    bool thrown = false;
    try{
        std::invoke(method, vs, std::forward<Args>(args)...);
    } catch (const std::out_of_range& e) {
        thrown = true;
    } catch (const std::exception& e) {
        assert(false);
    }
    assert(thrown);
}

void plainTest(void) {
    VersionedStore vs;
    assert(vs.currentVersion() == 0);
    vs.set("a", "Hello");           // Version 1
    vs.set("b", "World");           // Version 2
    vs.set("a", "foo");             // Version 3
    vs.erase("a");                  // Version 4
    assert(vs.erase("a") == false);
    vs.set("a", "bar");             // Version 5
    vs.set("a", "bar");             // Version 6
    assert(vs.currentVersion() == 6);
    assert(vs.getAt("a", 0) == std::nullopt);
    assert(vs.getAt("a", 2) == "Hello");
    assert(vs.getAt("a", 4) == std::nullopt);
    assert(vs.getAt("a", 3) == "foo");
    assert(vs.erase("c") == false);
    assert(vs.get("a") == "bar");
    assert(vs.get("b") == "World");
    assert(vs.get("c") == std::nullopt);
    vs.set("a", "");               // Version 7
    assert(vs.get("a") == "");
    assertVSThrow(vs, &VersionedStore::getAt, "a", 8);
    assertVSThrow(vs, &VersionedStore::getAt, "c", 8);
    vs.applyBatch({{"a", "Egg"}, {"b", "Chicken"}, {"c", "spam"}}); // Version 8
    assert(vs.get("a") == "Egg");
    assert(vs.get("b") == "Chicken");
    assert(vs.get("c") == "spam");
}

void batchTest(void) {
    VersionedStore vs;
    vs.set("a", "x");
    bool result = vs.applyBatch({
        {"a", "y"},
        {"a", "z"}
    });
    assert(result == false);
    assert(vs.currentVersion() == 1);
    assert(vs.get("a") == "x");
}

// -1: disabled
//  0: fail on the next allocation
//  n: allow n allocations before failing
static std::ptrdiff_t failAfter = -1;

void* operator new(std::size_t size) {
    if (failAfter == 0) {
        failAfter = -1;
        throw std::bad_alloc{};
    }
    if (failAfter > 0) { --failAfter; }
    if (void* ptr = std::malloc(size == 0 ? 1 : size)) { return ptr; }
    throw std::bad_alloc{};
}

void operator delete(void* ptr) noexcept { std::free(ptr); }
void operator delete(void* ptr, std::size_t) noexcept { std::free(ptr); }

void memoryTest(void) {
    VersionedStore vs;
    assert(vs.currentVersion() == 0);
    vs.set("a", "Hello");           // Version 1
    vs.set("b", "World");           // Version 2
    vs.set("a", "foo");             // Version 3
    vs.erase("a");                  // Version 4
    vs.set("a", "bar");             // Version 5
    assert(vs.currentVersion() == 5);
    failAfter = 0;
    try{ vs.set("a", "Hello"); }
    catch (const std::exception& e) { vs.set("a", "Hello"); } // Version 6
    assert(vs.get("a") == "Hello");
    failAfter = 3;
    for(int i=0; i<20; i++) {
        try{ vs.set("b", std::to_string(i)); }
        catch (const std::exception& e) { vs.set("b", std::to_string(i)); } // Version 7~26
    }
    for(int i=7; i<27; i++) {
        assert(vs.getAt("b", i) == std::to_string(i-7));
    }
    assert(vs.get("a") == "Hello");
    vs.set("b", "chk");
    assert(vs.get("b") == "chk");
}

int main(void) {
    plainTest();
    batchTest();
    memoryTest();
    return 0;
}
