#pragma once

#include "messages.hpp"
#include "registry.hpp"

#define TEST(name)                                                             \
    void name(uint64_t &warnings_);                                            \
    static ::probare::TestRegister probare_register_##name{__FILE__, #name,    \
                                                           &name, false};      \
    void name([[maybe_unused]] uint64_t &warnings_)

#define TEST_NO_PARALLEL(name)                                                 \
    void name(uint64_t &warnings_);                                            \
    static ::probare::TestRegister probare_register_##name{__FILE__, #name,    \
                                                           &name, true};       \
    void name([[maybe_unused]] uint64_t &warnings_)
