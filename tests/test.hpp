// This file is part of akari.

// Copyright © 2026 yahagikimuthi

// akari is free software: you can redistribute it and/or modify it under the terms of the GNU
// General Public License as published by the Free Software Foundation, either version 3 of the
// License, or (at your option) any later version.

// akari is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even
// the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General
// Public License for more details.

// You should have received a copy of the GNU General Public License along with akari; see the
// file COPYING. If not, see <https://www.gnu.org/licenses/>.

#pragma once

#include <cstdio>
#include <expected>
#include <print>

#include "akr/akr.hpp"

[[nodiscard]] inline auto fail1() -> std::expected<void, akr::error> {
    return akr::throw_logic("Fail1.");
}

[[nodiscard]] inline auto fail2() -> std::expected<void, akr::error> {
    return fail1().error().rethrow_runtime("Fail.");
}

inline void test1() {
    std::println(stderr, "{}", fail1().error().what());
}

inline void test2() {
    std::println(stderr, "{}", fail2().error().what());
}