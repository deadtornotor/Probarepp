#pragma once

#include "messages.hpp"
#include "registry.hpp"

#define TEST(name)                                                             \
    void name();                                                               \
    static ::probare::TestRegister probare_register_##name{__FILE__, #name,    \
                                                           &name, false};      \
    void name()

#define TEST_NO_PARALLEL(name)                                                 \
    void name();                                                               \
    static ::probare::TestRegister probare_register_##name{__FILE__, #name,    \
                                                           &name, true};       \
    void name()
