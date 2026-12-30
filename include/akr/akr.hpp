// This file is part of akari.

// Copyright © 2026 yahagikimuthi

// akari is free software: you can redistribute it and/or modify it under the terms of the GNU
// General Public License as published by the Free Software Foundation, either version 3 of the
// License, or (at your option) any later version.

// akari is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even
// the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General
// Public License for more details.

// You should have received a copy of the GNU General Public License along with akari. If not, see
// <https://www.gnu.org/licenses/>.

#pragma once

#include <expected>
#include <functional>
#include <memory>
#include <string>
#include <string_view>

namespace akr {
void set_debug_fn(std::function<void(std::string_view)> fn) noexcept;

void use_default_debugger() noexcept;

void reset_debugger() noexcept;

void notify(const std::string_view msg);

[[noreturn]] void terminate(const std::string_view msg);

[[nodiscard]] auto fail(const std::string_view msg) -> bool;

class error final {
    class impl;

  public:
    error(const error&);
    auto operator=(const error&) -> error&;
    error(error&&) noexcept;
    auto operator=(error&&) noexcept -> error&;
    ~error() noexcept;

    [[nodiscard]] static auto throw_logic(const std::string_view msg) -> std::unexpected<error>;

    [[nodiscard]] static auto throw_runtime(const std::string_view msg) -> std::unexpected<error>;

    [[nodiscard]] auto what() const -> std::string;

    [[noreturn]] void panic() const;

    [[nodiscard]] auto rethrow_logic(const std::string_view msg) const -> std::unexpected<error>;

    [[nodiscard]] auto rethrow_runtime(const std::string_view msg) const -> std::unexpected<error>;

  private:
    explicit error(std::indirect<error::impl> impl) noexcept;

    std::indirect<error::impl> impl_;
};

[[nodiscard]] auto throw_logic(const std::string_view msg) -> std::unexpected<error>;

[[nodiscard]] auto throw_runtime(const std::string_view msg) -> std::unexpected<error>;
}  // namespace akr